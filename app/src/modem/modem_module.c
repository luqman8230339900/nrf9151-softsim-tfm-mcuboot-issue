#include "modem_module.h"
#include <modem/nrf_modem_lib.h>
#include <modem/lte_lc.h>
#include <modem/modem_info.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(modem_module, CONFIG_APP_LOG_LEVEL);

static bool connected = false;

int modem_module_init(char *imei_buf, size_t buf_size)
{
	int ret;
	
	LOG_INF("Initializing modem");
	
	ret = nrf_modem_lib_init();
	if (ret < 0) {
		LOG_ERR("Modem init failed: %d", ret);
		return ret;
	}
	
	ret = modem_info_init();
	if (ret < 0) {
		LOG_ERR("Modem info init failed: %d", ret);
		return ret;
	}
	
	/* Get IMEI */
	ret = modem_info_string_get(MODEM_INFO_IMEI, imei_buf, buf_size);
	if (ret < 0) {
		LOG_ERR("Failed to get IMEI: %d", ret);
		return ret;
	}
	
	LOG_INF("Modem initialized, IMEI: %s", imei_buf);
	return 0;
}

int modem_module_connect(void)
{
	int ret;
	
	LOG_INF("Connecting to LTE network...");
	
	ret = lte_lc_connect();
	if (ret < 0) {
		LOG_ERR("LTE connection failed: %d", ret);
		return ret;
	}
	
	connected = true;
	LOG_INF("Connected to LTE network");
	return 0;
}

bool modem_module_is_connected(void)
{
	return connected;
}

int modem_module_disconnect(void)
{
	int ret = lte_lc_offline();
	if (ret == 0) {
		connected = false;
	}
	return ret;
}