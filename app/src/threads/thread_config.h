#ifndef THREAD_CONFIG_H
#define THREAD_CONFIG_H

#include <zephyr/kernel.h>

/* Thread stack sizes */
#define MAIN_STACK_SIZE       4096
#define LWM2M_STACK_SIZE      4096
#define SENSOR_STACK_SIZE     2048
#define POWER_STACK_SIZE      1024
#define LOGGER_STACK_SIZE     2048

/* Thread priorities (lower = higher priority) */
#define LWM2M_THREAD_PRIORITY   5
#define POWER_THREAD_PRIORITY   6
#define SENSOR_THREAD_PRIORITY  7
#define LOGGER_THREAD_PRIORITY  8

/* Message queue sizes */
#define SENSOR_QUEUE_SIZE     10
#define LWM2M_QUEUE_SIZE      20

/* Sensor data structure */
struct sensor_data {
    float temperature;
    float humidity;
    float pressure;
    int64_t timestamp;
};

/* Power data structure */
struct power_data {
    bool usb_connected;
    uint8_t battery_level;
    bool charging;
};

/* LwM2M message types */
enum lwm2m_msg_type {
    LWM2M_MSG_SENSOR_DATA,
    LWM2M_MSG_POWER_STATUS,
    LWM2M_MSG_CONFIG_UPDATE,
};

struct lwm2m_message {
    enum lwm2m_msg_type type;
    union {
        struct sensor_data sensor;
        struct power_data power;
    } data;
};

/* DECLARATIONS ONLY - defined in thread_init.c */
extern struct k_msgq sensor_msgq;
extern struct k_msgq lwm2m_msgq;
extern struct k_sem lwm2m_connected_sem;
extern struct k_mutex sensor_mutex;

#endif /* THREAD_CONFIG_H */