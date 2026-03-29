#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "thread_config.h"

LOG_MODULE_REGISTER(power_thread, CONFIG_APP_LOG_LEVEL);

static struct power_data current_power_state = {
    .usb_connected = false,
    .battery_level = 100,
    .charging = false,
};

/* Dummy USB detection - simulates USB plug/unplug */
static bool check_usb_connected(void)
{
    /* TODO: Replace with actual GPIO when hardware ready */
    /* For now, simulate USB always connected for testing */
    static bool usb_state = true;  // Change to false to test battery mode
    
    return usb_state;
}

/* Dummy battery level - simulates battery discharge/charge */
static uint8_t read_battery_level(void)
{
    /* TODO: Replace with actual PMIC read when hardware ready */
    /* For now, simulate battery behavior */
    static uint8_t battery = 95;
    
    if (!current_power_state.usb_connected) {
        /* Discharge slowly when on battery */
        if (battery > 0) {
            battery--;
        }
    } else {
        /* Charge when USB connected */
        if (battery < 100) {
            battery += 2;
        }
    }
    
    return battery;
}

static void update_power_mode(bool usb_connected)
{
    if (usb_connected && !current_power_state.usb_connected) {
        /* USB just connected */
        LOG_INF("USB connected - entering CHARGING MODE");
        
        /* TODO: Enable when LwM2M integration ready */
        #if 0
        lwm2m_engine_set_queue_mode(false);
        lte_lc_psm_req(false);
        #endif
        
        LOG_INF("CHARGING MODE: Always awake, fast updates");
        
    } else if (!usb_connected && current_power_state.usb_connected) {
        /* USB disconnected */
        LOG_INF("USB disconnected - entering BATTERY MODE");
        
        /* TODO: Enable when LwM2M integration ready */
        #if 0
        lwm2m_engine_set_queue_mode(true);
        lte_lc_psm_req(true);
        #endif
        
        LOG_INF("BATTERY MODE: Sleep enabled, power saving");
    }
}

void power_thread_fn(void *arg1, void *arg2, void *arg3)
{
    struct lwm2m_message msg;
    int ret;
    
    LOG_INF("Power thread started (DUMMY MODE - no GPIO)");
    
    /* Initial state */
    current_power_state.usb_connected = check_usb_connected();
    current_power_state.battery_level = read_battery_level();
    current_power_state.charging = current_power_state.usb_connected;
    
    LOG_INF("Initial power state: USB=%d, Battery=%d%%, Charging=%d",
            current_power_state.usb_connected,
            current_power_state.battery_level,
            current_power_state.charging);
    
    while (1) {
        bool usb_now = check_usb_connected();
        uint8_t battery_now = read_battery_level();
        
        /* Check for USB state change */
        if (usb_now != current_power_state.usb_connected) {
            update_power_mode(usb_now);
            current_power_state.usb_connected = usb_now;
            current_power_state.charging = usb_now;
        }
        
        /* Update battery level */
        current_power_state.battery_level = battery_now;
        
        /* Log power state every cycle */
        LOG_DBG("Power: USB=%d, Battery=%d%%, Charging=%d",
                current_power_state.usb_connected,
                current_power_state.battery_level,
                current_power_state.charging);
        
        /* Check for significant battery change (>5%) or any USB change */
        static uint8_t last_reported_battery = 0;
        static bool last_reported_usb = false;
        
        if ((abs(battery_now - last_reported_battery) > 5) ||
            (usb_now != last_reported_usb)) {
            
            LOG_INF("Power state changed - sending to LwM2M");
            
            /* Send update to LwM2M */
            msg.type = LWM2M_MSG_POWER_STATUS;
            msg.data.power = current_power_state;
            
            ret = k_msgq_put(&lwm2m_msgq, &msg, K_NO_WAIT);
            if (ret < 0) {
                LOG_WRN("LwM2M queue full, power update dropped");
            } else {
                LOG_INF("Power update sent: Battery=%d%%, USB=%d",
                        battery_now, usb_now);
                last_reported_battery = battery_now;
                last_reported_usb = usb_now;
            }
        }
        
        /* Check every 30 seconds */
        k_sleep(K_SECONDS(30));
    }
}

/* Define the thread */
// K_THREAD_DEFINE(power_thread, POWER_STACK_SIZE, power_thread_fn,
//                 NULL, NULL, NULL, POWER_THREAD_PRIORITY, 0, 0);