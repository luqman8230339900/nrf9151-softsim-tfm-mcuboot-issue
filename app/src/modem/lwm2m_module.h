#ifndef LWM2M_MODULE_H
#define LWM2M_MODULE_H

#include <zephyr/kernel.h>
#include <zephyr/net/lwm2m.h>

/**
 * @brief Initialize LwM2M client with certificates
 * @param endpoint_name Unique endpoint name (e.g., "urn:imei:123456")
 * @return 0 on success, negative on error
 */
int lwm2m_module_init(const char *endpoint_name);

/**
 * @brief Start LwM2M client and connect to server
 * @return 0 on success, negative on error
 */
int lwm2m_module_start(void);

/**
 * @brief Stop LwM2M client
 */
void lwm2m_module_stop(void);

/**
 * @brief Check if LwM2M is connected to server
 * @return true if connected, false otherwise
 */
bool lwm2m_module_is_connected(void);

/**
 * @brief Get LwM2M client context
 * @return Pointer to lwm2m_ctx
 */
struct lwm2m_ctx *lwm2m_module_get_client(void);

/**
 * @brief Update temperature sensor value
 * @param temperature Temperature in Celsius
 */
void lwm2m_module_update_temperature(double temperature);

/**
 * @brief Update humidity sensor value
 * @param humidity Humidity in percentage
 */
void lwm2m_module_update_humidity(double humidity);

/**
 * @brief Update battery level
 * @param level Battery level 0-100%
 */
void lwm2m_module_update_battery(uint8_t level);

/**
 * @brief Update power source status
 * @param usb_connected true if USB connected
 */
void lwm2m_module_update_power_source(bool usb_connected);

#endif /* LWM2M_MODULE_H */