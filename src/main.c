#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h" // Required for accurate hardware timestamps

// Include our custom C drivers
#include "i2c_config.h"
#include "sht30_driver.h"
#include "ntc_driver.h"
#include "anomaly_engine.h"

// The exact memory structure we will send to the Raspberry Pi
// Total size: 4 + 4 + 4 + 4 + 1 = 17 bytes
typedef struct __attribute__((packed)) {
    uint32_t timestamp_ms;
    float ntc_temp;
    float sht_temp;
    float humidity;
    uint8_t alert_code; 
} sensor_payload_t;

void app_main(void) 
{
    printf("Initializing BLDC Diagnostics (Dual I2C Mode)...\n");

    // Initialize hardware peripherals
    i2c_master_init(); // I2C0 for sensors
    i2c_slave_init();  // I2C1 for Raspberry Pi comms
    ntc_init();

    sensor_payload_t payload;

    while (1) {
        // 1. Get Uptime Timestamp in milliseconds
        payload.timestamp_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);

        // 2. Read Sensors
        payload.ntc_temp = ntc_read_temp();
        payload.sht_temp = 0.0f; 
        payload.humidity = 0.0f;
        sht30_read(&payload.sht_temp, &payload.humidity);

        // 3. Evaluate Anomalies and get the integer code
        payload.alert_code = evaluate_anomalies_code(payload.ntc_temp, payload.sht_temp, payload.humidity);

        // 4. Print to Serial Monitor for human debugging
        printf("{\"time_ms\":%lu,\"ntc\":%.2f,\"sht_temp\":%.2f,\"hum\":%.2f,\"alert\":\"%s\"}\n",
               payload.timestamp_ms, payload.ntc_temp, payload.sht_temp, payload.humidity, get_alert_string(payload.alert_code));

        // 5. Load the 17-byte payload into the I2C Slave Buffer.
        // The ESP32 will hold this in memory. When the RPi asks for data, 
        // the ESP32 hardware will automatically send these 17 bytes.
        i2c_slave_write_buffer(I2C_SLAVE_NUM, (uint8_t*)&payload, sizeof(sensor_payload_t), pdMS_TO_TICKS(10));

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}