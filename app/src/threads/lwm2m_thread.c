#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "../modem/lwm2m_module.h"
#include "thread_config.h"

LOG_MODULE_REGISTER(lwm2m_thread, CONFIG_APP_LOG_LEVEL);

void lwm2m_thread_fn(void *arg1, void *arg2, void *arg3)
{
	struct lwm2m_message msg;
	int ret;
	
	LOG_INF("LwM2M thread started");
	k_sleep(K_SECONDS(10));
	LOG_INF("LwM2M thread ready");
	
	while (1) {
		ret = k_msgq_get(&lwm2m_msgq, &msg, K_SECONDS(10));
		
		if (ret == 0) {
			switch (msg.type) {
			case LWM2M_MSG_SENSOR_DATA:
				LOG_INF("Sensor update: T=%.2f°C H=%.1f%%",
				        (double)msg.data.sensor.temperature,
				        (double)msg.data.sensor.humidity);
				
				lwm2m_module_update_temperature(msg.data.sensor.temperature);
				lwm2m_module_update_humidity(msg.data.sensor.humidity);
				break;
				
			case LWM2M_MSG_POWER_STATUS:
				LOG_INF("Power update: USB=%d Battery=%d%%",
				        msg.data.power.usb_connected,
				        msg.data.power.battery_level);
				
				lwm2m_module_update_battery(msg.data.power.battery_level);
				lwm2m_module_update_power_source(msg.data.power.usb_connected);
				break;
			}
		}
	}
}

// K_THREAD_DEFINE(lwm2m_thread, LWM2M_STACK_SIZE, lwm2m_thread_fn,
//                 NULL, NULL, NULL, LWM2M_THREAD_PRIORITY, 0, 0);