#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "i2c_config.h"
#include "sht30_driver.h"
#include "ntc_driver.h"
#include "anomaly_engine.h"
#include "cloud_driver.h"

void app_main(void) 
{
    printf("Initializing BLDC DAQ (Read -> Eval -> Serial -> Cloud)...\n");

    i2c_master_init(); 
    ntc_init();
    wifi_init_sta(); 

    uint8_t loop_counter = 0;
    esp_log_level_set("esp-x509-crt-bundle", ESP_LOG_WARN);
    while (1) {
        // 1. Get the 3 Readings
        float temperature_ntc = ntc_read_temp(); 
        float sht_temp = 0.0f, sht_humidity = 0.0f;
        sht30_read(&sht_temp, &sht_humidity); 

        // 2. Do Anomaly Threshold
        const char* alert = evaluate_system_state(temperature_ntc, sht_temp, sht_humidity);

        // 3. Present onto Serial Monitor
        printf("Temp_ntc: %.2f C | Temp_sht: %.2f C | Hum_sht: %.2f %% | Alert: %s\n", 
               temperature_ntc, sht_temp, sht_humidity, alert);

        // 4. Go to Cloud (Every 4th loop = Every 2 seconds)
        loop_counter++;
        if (loop_counter >= 4) {
            char line_protocol[256];
            snprintf(line_protocol, sizeof(line_protocol), 
                     "bldc_motor,device=esp32 temperature_ntc=%.2f,sht_temp=%.2f,sht_humidity=%.2f,alert=\"%s\"",
                     temperature_ntc, sht_temp, sht_humidity, alert);
            
            influxdb_post_telemetry(line_protocol);
            loop_counter = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}