#include <zephyr/kernel.h>
#include "thread_config.h"

/* Define message queues - ONLY ONCE */
K_MSGQ_DEFINE(sensor_msgq, sizeof(struct sensor_data), SENSOR_QUEUE_SIZE, 4);
K_MSGQ_DEFINE(lwm2m_msgq, sizeof(struct lwm2m_message), LWM2M_QUEUE_SIZE, 4);

/* Define semaphores and mutexes - ONLY ONCE */
K_SEM_DEFINE(lwm2m_connected_sem, 0, 1);
K_MUTEX_DEFINE(sensor_mutex);