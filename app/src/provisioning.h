#ifndef PROVISIONING_H_
#define PROVISIONING_H_

#include <zephyr/kernel.h>

/* Provisioning server configuration */
#define PROVISION_SERVER_HOST "18.208.250.9"
#define PROVISION_SERVER_PORT 8443

/* Check if device has unique certificate, if not provision it */
int check_and_provision_device(char *device_cert_out, size_t cert_buf_size);

/* Check if device is already provisioned */
bool is_device_provisioned(void);

#endif