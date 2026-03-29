#ifndef MODEM_MODULE_H
#define MODEM_MODULE_H

#include <zephyr/kernel.h>

/**
 * @brief Initialize modem library and get IMEI
 * @param imei_buf Buffer to store IMEI (min 16 bytes)
 * @return 0 on success, negative on error
 */
int modem_module_init(char *imei_buf, size_t buf_size);

/**
 * @brief Connect to LTE network (blocking)
 * @return 0 on success, negative on error
 */
int modem_module_connect(void);

/**
 * @brief Get modem connection status
 * @return true if connected, false otherwise
 */
bool modem_module_is_connected(void);

/**
 * @brief Disconnect from LTE
 * @return 0 on success, negative on error
 */
int modem_module_disconnect(void);

#endif /* MODEM_MODULE_H */