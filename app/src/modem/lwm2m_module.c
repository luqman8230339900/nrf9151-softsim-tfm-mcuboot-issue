#include "lwm2m_module.h"
#include <net/lwm2m_client_utils.h>
#include <zephyr/logging/log.h>
#include "../certificates.h"
#include "../modem/lwm2m_module.h"
#include "../threads/thread_config.h"

LOG_MODULE_REGISTER(lwm2m_module, CONFIG_APP_LOG_LEVEL);

#define LWM2M_SECURITY_CERTIFICATE 2

static struct lwm2m_ctx client = {0};
static bool connected = false;
static char endpoint_name_buf[64];
static K_MUTEX_DEFINE(lwm2m_mutex);

/* Forward declarations */
static void rd_client_event(struct lwm2m_ctx *client, 
                            enum lwm2m_rd_client_event client_event);

#if defined(CONFIG_LWM2M_CLIENT_UTILS_FIRMWARE_UPDATE_OBJ_SUPPORT)
static int lwm2m_firmware_event_cb(struct lwm2m_fota_event *event)
{
	LOG_INF("FOTA event: %d", event->id);
	
	switch (event->id) {
	case LWM2M_FOTA_DOWNLOAD_START:
		LOG_INF("FOTA download started");
		break;
	case LWM2M_FOTA_DOWNLOAD_FINISHED:
		LOG_INF("FOTA download finished");
		break;
	case LWM2M_FOTA_UPDATE_IMAGE_REQ:
		LOG_INF("FOTA update requested");
		break;
	case LWM2M_FOTA_UPDATE_ERROR:
		LOG_ERR("FOTA update error");
		break;
	default:
		break;
	}
	
	return 0;
}
#endif

int lwm2m_module_init(const char *endpoint_name)
{
	int ret;
	
	LOG_INF("Initializing LwM2M client");
	
	strncpy(endpoint_name_buf, endpoint_name, sizeof(endpoint_name_buf) - 1);
	
	lwm2m_update_device_service_period(0);
	
	/* Initialize security with certificates */
	lwm2m_init_security(&client, endpoint_name_buf, NULL);
	
	/* Configure server URL */
	lwm2m_set_string(&LWM2M_OBJ(LWM2M_OBJECT_SECURITY_ID, 0, 0),
	                 CONFIG_LWM2M_CLIENT_UTILS_SERVER);
	
	/* Set security mode to X.509 certificates */
	lwm2m_set_u8(&LWM2M_OBJ(LWM2M_OBJECT_SECURITY_ID, 0, 2),
	             LWM2M_SECURITY_CERTIFICATE);
	
	/* Set certificates */
	lwm2m_set_opaque(&LWM2M_OBJ(LWM2M_OBJECT_SECURITY_ID, 0, 3),
	                 client_cert, strlen(client_cert));
	lwm2m_set_opaque(&LWM2M_OBJ(LWM2M_OBJECT_SECURITY_ID, 0, 4),
	                 server_ca_cert, strlen(server_ca_cert));
	lwm2m_set_opaque(&LWM2M_OBJ(LWM2M_OBJECT_SECURITY_ID, 0, 5),
	                 client_key, strlen(client_key));
	
#if defined(CONFIG_LWM2M_CLIENT_UTILS_FIRMWARE_UPDATE_OBJ_SUPPORT)
	ret = lwm2m_init_firmware_cb(lwm2m_firmware_event_cb);
	if (ret < 0) {
		LOG_ERR("Failed to register FOTA callback: %d", ret);
	}
	
	/* Reset firmware state */
	uint8_t idle_state = 0;
	lwm2m_set_u8(&LWM2M_OBJ(5, 0, 3), idle_state);
#endif
	
	/* Create sensor objects */
	ret = lwm2m_create_object_inst(&LWM2M_OBJ(3303, 0));
	if (ret == 0) {
		LOG_INF("Created temperature sensor object");
		lwm2m_set_string(&LWM2M_OBJ(3303, 0, 5701), "Cel");
		lwm2m_set_f64(&LWM2M_OBJ(3303, 0, 5700), 25.0);
	} else {
		LOG_ERR("Failed to create temp sensor: %d", ret);
	}
	
	ret = lwm2m_create_object_inst(&LWM2M_OBJ(3304, 0));
	if (ret == 0) {
		LOG_INF("Created humidity sensor object");
		lwm2m_set_string(&LWM2M_OBJ(3304, 0, 5701), "%");
		lwm2m_set_f64(&LWM2M_OBJ(3304, 0, 5700), 50.0);
	} else {
		LOG_ERR("Failed to create humidity sensor: %d", ret);
	}
	
	ret = lwm2m_create_object_inst(&LWM2M_OBJ(3316, 0));
	if (ret == 0) {
		LOG_INF("Created voltage sensor object");
		lwm2m_set_u8(&LWM2M_OBJ(3316, 0, 0), 1);
		lwm2m_set_u8(&LWM2M_OBJ(3316, 0, 1), 100);
	} else {
		LOG_ERR("Failed to create voltage sensor: %d", ret);
	}
	
	LOG_INF("LwM2M client initialized");
	return 0;
}

int lwm2m_module_start(void)
{
	int ret;
	
	LOG_INF("Starting LwM2M client");
	
	ret = lwm2m_rd_client_start(&client, endpoint_name_buf, 0,
	                            rd_client_event, NULL);
	if (ret < 0) {
		LOG_ERR("Failed to start LwM2M client: %d", ret);
		return ret;
	}
	
	return 0;
}

void lwm2m_module_stop(void)
{
	lwm2m_rd_client_stop(&client, NULL, false);
	connected = false;
}

bool lwm2m_module_is_connected(void)
{
	return connected;
}

struct lwm2m_ctx *lwm2m_module_get_client(void)
{
	return &client;
}

void lwm2m_module_update_temperature(double temperature)
{
	if (!connected) return; 
	k_mutex_lock(&lwm2m_mutex, K_FOREVER);
	lwm2m_set_f64(&LWM2M_OBJ(3303, 0, 5700), temperature);
	lwm2m_notify_observer(&LWM2M_OBJ(3303, 0, 5700));
	k_mutex_unlock(&lwm2m_mutex);
}

void lwm2m_module_update_humidity(double humidity)
{
	if (!connected) return; 
	k_mutex_lock(&lwm2m_mutex, K_FOREVER);
	lwm2m_set_f64(&LWM2M_OBJ(3304, 0, 5700), humidity);
	lwm2m_notify_observer(&LWM2M_OBJ(3304, 0, 5700));
	k_mutex_unlock(&lwm2m_mutex);
}

void lwm2m_module_update_battery(uint8_t level)
{
    if (!connected) return; 
    k_mutex_lock(&lwm2m_mutex, K_FOREVER);
    lwm2m_set_u8(&LWM2M_OBJ(3, 0, 9), level);
    lwm2m_notify_observer(&LWM2M_OBJ(3, 0, 9));
    k_mutex_unlock(&lwm2m_mutex);
}

void lwm2m_module_update_power_source(bool usb_connected)
{
	if (!connected) return;
	k_mutex_lock(&lwm2m_mutex, K_FOREVER);
	lwm2m_set_u8(&LWM2M_OBJ(3316, 0, 0), usb_connected ? 1 : 0);
	lwm2m_notify_observer(&LWM2M_OBJ(3316, 0, 0));
	k_mutex_unlock(&lwm2m_mutex);
}

/* LwM2M callbacks */
void client_acknowledge(void)
{
	lwm2m_acknowledge(&client);
}

static void rd_client_event(struct lwm2m_ctx *client,
                            enum lwm2m_rd_client_event client_event)
{
	switch (client_event) {
	case LWM2M_RD_CLIENT_EVENT_REGISTRATION_COMPLETE:
		LOG_INF("LwM2M registered to server");
		connected = true;
		k_sem_give(&lwm2m_connected_sem);
		break;
		
	case LWM2M_RD_CLIENT_EVENT_DISCONNECT:
		LOG_WRN("LwM2M disconnected");
		connected = false;
		break;
		
	case LWM2M_RD_CLIENT_EVENT_NETWORK_ERROR:
		LOG_ERR("LwM2M network error");
		connected = false;
		break;
		
	default:
		break;
	}
}