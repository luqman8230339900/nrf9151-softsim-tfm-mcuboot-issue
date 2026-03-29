#include <zephyr/kernel.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>
#include "thread_config.h"

LOG_MODULE_REGISTER(sensor_thread, CONFIG_APP_LOG_LEVEL);

// Dummy sensor for now - will be replaced with real BME280
static int read_sensors(struct sensor_data *data)
{
    // TODO: Replace with real sensor reading
    static float temp = 25.0f;
    static float humidity = 50.0f;
    static float pressure = 101.3f;
    
    k_mutex_lock(&sensor_mutex, K_FOREVER);
    
    // Simulate sensor variation
    temp += 0.1f;
    humidity += 0.5f;
    
    data->temperature = temp;
    data->humidity = humidity;
    data->pressure = pressure;
    data->timestamp = k_uptime_get();
    
    k_mutex_unlock(&sensor_mutex);
    
    LOG_DBG("Sensor read: T=%.2f°C H=%.1f%% P=%.1fkPa",
            (double)data->temperature, (double)data->humidity, (double)data->pressure);
    
    return 0;
}

void sensor_thread_fn(void *arg1, void *arg2, void *arg3)
{
    struct sensor_data data;
    struct lwm2m_message msg;
    int ret;
    
    LOG_INF("Sensor thread started (DUMMY MODE - no hardware)");
    
    /* Wait for LwM2M to connect before sending data */
    k_sem_take(&lwm2m_connected_sem, K_FOREVER);
    LOG_INF("LwM2M connected, starting sensor readings");
    
    while (1) {
        /* Read sensors */
        ret = read_sensors(&data);
        if (ret == 0) {
            /* Send to logger thread */
            ret = k_msgq_put(&sensor_msgq, &data, K_NO_WAIT);
            if (ret < 0) {
                LOG_WRN("Sensor queue full, data dropped");
            }
            
            /* Send to LwM2M thread */
            msg.type = LWM2M_MSG_SENSOR_DATA;
            msg.data.sensor = data;
            
            ret = k_msgq_put(&lwm2m_msgq, &msg, K_NO_WAIT);
            if (ret < 0) {
                LOG_WRN("LwM2M queue full, data dropped");
            }
        }
        
        /* Sleep for configured interval */
        k_sleep(K_MINUTES(1));  // 1 minute for testing
    }
}

/* Define the thread */
// K_THREAD_DEFINE(sensor_thread, SENSOR_STACK_SIZE, sensor_thread_fn,
//                 NULL, NULL, NULL, SENSOR_THREAD_PRIORITY, 0, 0);