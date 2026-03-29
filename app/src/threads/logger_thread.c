#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "thread_config.h"

LOG_MODULE_REGISTER(logger_thread, CONFIG_APP_LOG_LEVEL);

void logger_thread_fn(void *arg1, void *arg2, void *arg3)
{
    struct sensor_data data;
    int ret;
    
    LOG_INF("Logger thread started");
    
    while (1) {
        /* Wait for sensor data */
        ret = k_msgq_get(&sensor_msgq, &data, K_FOREVER);
        
        if (ret == 0) {
            /* Print to console */
            printk("\n=== SENSOR DATA ===\n");
            printk("Timestamp: %lld ms\n", data.timestamp);
            printk("Temperature: %.2f °C\n", (double)data.temperature);
            printk("Humidity: %.1f %%\n", (double)data.humidity);
            printk("Pressure: %.1f kPa\n", (double)data.pressure);
            printk("==================\n\n");
        }
    }
}

/* Define the thread */
K_THREAD_DEFINE(logger_thread, LOGGER_STACK_SIZE, logger_thread_fn,
                NULL, NULL, NULL, LOGGER_THREAD_PRIORITY, 0, 0);