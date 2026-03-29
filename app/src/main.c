#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "modem/modem_module.h"
#include "modem/lwm2m_module.h"

#include <nrf_softsim.h>

#include <modem/nrf_modem_lib.h>
LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#define IMEI_LEN 15
#define ENDPOINT_NAME_LEN 32

int main(void)
{
	int ret;
	char imei_buf[IMEI_LEN + 8];
	char endpoint_name[ENDPOINT_NAME_LEN];
	
	LOG_INF("=== Softsim IoT Device Starting");
	LOG_INF("Firmware version: v1.0.0");
	
	/* Initialize modem and get IMEI */
	ret = modem_module_init(imei_buf, sizeof(imei_buf));
	if (ret < 0) {
		LOG_ERR("Modem initialization failed");
		return 0;
	}
	
	/* Create endpoint name from IMEI */
	snprintk(endpoint_name, sizeof(endpoint_name), 
	         "urn:imei:%.*s", IMEI_LEN, imei_buf);
	LOG_INF("Endpoint: %s", endpoint_name);
	
	/* Connect to LTE network */
	ret = modem_module_connect();
	if (ret < 0) {
		LOG_ERR("LTE connection failed");
		return 0;
	}
	
	/* Initialize LwM2M client */
	ret = lwm2m_module_init(endpoint_name);
	if (ret < 0) {
		LOG_ERR("LwM2M initialization failed");
		return 0;
	}
	
	/* Start LwM2M client */
	ret = lwm2m_module_start();
	if (ret < 0) {
		LOG_ERR("LwM2M start failed");
		return 0;
	}
	
	LOG_INF("All systems operational");
	LOG_INF("Background threads: LwM2M, Sensor, Power, Logger");
	
	/* Main monitoring loop */
	while (1) {
		k_sleep(K_MINUTES(5));
		
		/* System health monitoring */
		LOG_INF("System running - LTE:%d LwM2M:%d",
		        modem_module_is_connected(),
		        lwm2m_module_is_connected());
	}
	
	return 0;
}