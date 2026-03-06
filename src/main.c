#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h" // For accurate uptime

#include "i2c_config.h"
#include "sht30_driver.h"
#include "ntc_driver.h"
#include "anomaly_engine.h"

void app_main(void) 
{
    printf("Initializing Stage 1: BLDC Sensor Bench Test...\n");

    // Initialize only the hardware we are testing
    i2c_master_init(); 
    ntc_init();

    while (1) {
        // 1. Get Uptime Timestamp
        uint32_t uptime_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);

        // 2. Read Sensors
        float ntc_t = ntc_read_temp();
        float sht_t = 0.0f, hum = 0.0f;
        sht30_read(&sht_t, &hum);

        // 3. Evaluate Anomalies
        const char* alert = evaluate_anomalies(ntc_t, sht_t, hum);

        // 4. Print directly to the Serial Monitor
        printf("{\"time_ms\":%lu,\"ntc\":%.2f,\"sht_temp\":%.2f,\"hum\":%.2f,\"alert\":\"%s\"}\n",
               uptime_ms, ntc_t, sht_t, hum, alert);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}