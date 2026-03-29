#include "provisioning.h"
#include <zephyr/logging/log.h>
#include <zephyr/net/socket.h>
#include <modem/modem_info.h>
#include <zephyr/settings/settings.h>
#include <string.h>

LOG_MODULE_REGISTER(provisioning, CONFIG_APP_LOG_LEVEL);

#define DEVICE_CERT_KEY "prov/cert"
#define MAX_CERT_SIZE 2048

static char stored_cert[MAX_CERT_SIZE];
static bool cert_exists = false;

/* Static buffers to avoid stack overflow */
static char send_buf[1536];
static char recv_buf[4096];
static char json_body[1024];

/* Settings callback to load certificate from NVS */
static int cert_load_handler(const char *name, size_t len,
                             settings_read_cb read_cb, void *cb_arg)
{
    const char *next;
    
    if (settings_name_steq(name, "cert", &next) && !next) {
        if (len > sizeof(stored_cert)) {
            return -EINVAL;
        }
        
        if (read_cb(cb_arg, stored_cert, len) > 0) {
            cert_exists = true;
            LOG_INF("Device certificate loaded from storage");
            return 0;
        }
    }
    
    return -ENOENT;
}

SETTINGS_STATIC_HANDLER_DEFINE(prov, "prov", NULL, cert_load_handler, NULL, NULL);

int check_and_provision_device(char *device_cert_out, size_t cert_buf_size)
{
    char imei[16];
    int sock, ret;
    struct sockaddr_in addr;
    int total_received = 0;
    int max_attempts = 10;
    int attempts = 0;
    int idx = 0;
    char *cert_start, *cert_end, *p;
    int timeout_ms = 30000;
    
    /* Load settings */
    settings_load();
    
    /* Check if already provisioned */
    if (cert_exists) {
        LOG_INF("Device already provisioned");
        memcpy(device_cert_out, stored_cert, cert_buf_size);
        return 0;
    }
    
    LOG_INF("Device not provisioned - requesting certificate...");
    
    const char *dummy_pubkey = "-----BEGIN PUBLIC KEY-----\\n"
                                "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE3xwyUeVer866XVoUiOqNjC21+oWv\\n"
                                "fW2D4Ub0nRka/ojngfGe9qw3jFrE31TMnqKOc+HmWFB43AwAbNS78tvaxw==\\n"
                                "-----END PUBLIC KEY-----";
    
    /* Get IMEI */
    ret = modem_info_string_get(MODEM_INFO_IMEI, imei, sizeof(imei));
    if (ret < 0) {
        LOG_ERR("Failed to get IMEI: %d", ret);
        return ret;
    }
    
    LOG_INF("Provisioning device IMEI: %s", imei);
    
    /* Create socket */
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        LOG_ERR("Socket creation failed: %d", errno);
        return -errno;
    }
    
    /* Set socket timeouts - 30 seconds */
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout_ms, sizeof(timeout_ms));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout_ms, sizeof(timeout_ms));
    
    /* Connect to provisioning server */
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PROVISION_SERVER_PORT);
    zsock_inet_pton(AF_INET, PROVISION_SERVER_HOST, &addr.sin_addr);
    
    LOG_INF("Connecting to %s:%d...", PROVISION_SERVER_HOST, PROVISION_SERVER_PORT);
    
    ret = connect(sock, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        LOG_ERR("Connection failed: %d", errno);
        close(sock);
        return -errno;
    }
    
    LOG_INF("Connected! Sending provisioning request...");
    
    /* Build JSON request */
    snprintf(json_body, sizeof(json_body),
             "{\"imei\":\"%s\",\"public_key\":\"%s\"}",
             imei, dummy_pubkey);
    
    /* Build HTTP POST */
    snprintf(send_buf, sizeof(send_buf),
             "POST /provision HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Content-Type: application/json\r\n"
             "Content-Length: %d\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             PROVISION_SERVER_HOST,
             strlen(json_body),
             json_body);
    
    /* Send request */
    ret = send(sock, send_buf, strlen(send_buf), 0);
    if (ret < 0) {
        LOG_ERR("Send failed: %d", errno);
        close(sock);
        return -errno;
    }
    
    LOG_INF("Request sent (%d bytes), waiting for response...", ret);
    
    /* Receive response - loop until complete */
    memset(recv_buf, 0, sizeof(recv_buf));
    total_received = 0;
    attempts = 0;
    
    while (total_received < sizeof(recv_buf) - 1 && attempts < max_attempts) {
        LOG_DBG("Attempting recv (attempt %d/%d)...", attempts + 1, max_attempts);
        
        ret = recv(sock, recv_buf + total_received, 
                   sizeof(recv_buf) - 1 - total_received, 0);
        
        if (ret > 0) {
            total_received += ret;
            LOG_INF("Received %d bytes (total: %d)", ret, total_received);
            
            /* Check if we got the complete response (ends with }) */
            if (total_received > 0 && recv_buf[total_received - 1] == '}') {
                LOG_INF("Complete response received");
                break;
            }
        } else if (ret == 0) {
            /* Connection closed by server */
            LOG_INF("Server closed connection (total received: %d)", total_received);
            break;
        } else {
            /* Error */
            LOG_ERR("Receive error: %d (errno: %d)", ret, errno);
            
            if (errno == EAGAIN || errno == EWOULDBLOCK || errno == ETIMEDOUT) {
                attempts++;
                if (attempts >= max_attempts) {
                    LOG_ERR("Max receive attempts reached");
                    close(sock);
                    return -ETIMEDOUT;
                }
                k_sleep(K_MSEC(500));
                continue;
            }
            close(sock);
            return -errno;
        }
        
        attempts++;
    }
    
    close(sock);
    
    if (total_received <= 0) {
        LOG_ERR("No data received");
        return -EIO;
    }
    
    recv_buf[total_received] = '\0';
    LOG_INF("Received total %d bytes from server", total_received);
    
    /* Find certificate in JSON response */
    cert_start = strstr(recv_buf, "\"certificate\":\"");
    if (!cert_start) {
        LOG_ERR("No certificate in response");
        LOG_ERR("Response preview: %.200s", recv_buf);
        return -EINVAL;
    }
    
    cert_start += 15;
    cert_end = strchr(cert_start, '"');
    if (!cert_end) {
        LOG_ERR("Malformed certificate");
        return -EINVAL;
    }
    
    /* Unescape newlines and copy certificate */
    idx = 0;
    for (p = cert_start; p < cert_end && idx < cert_buf_size - 1; ) {
        if (p[0] == '\\' && p[1] == 'n') {
            device_cert_out[idx++] = '\n';
            p += 2;
        } else {
            device_cert_out[idx++] = *p++;
        }
    }
    device_cert_out[idx] = '\0';
    
    LOG_INF("Certificate extracted (%d bytes)", idx);
    
    /* Save to NVS */
    ret = settings_save_one(DEVICE_CERT_KEY, device_cert_out, strlen(device_cert_out));
    if (ret) {
        LOG_ERR("Failed to save certificate to NVS: %d", ret);
        return ret;
    }
    
    /* Update in-memory copy */
    strncpy(stored_cert, device_cert_out, sizeof(stored_cert));
    cert_exists = true;
    
    LOG_INF("✓ Device provisioned successfully!");
    LOG_INF("✓ Certificate saved to NVS");
    
    return 0;
}