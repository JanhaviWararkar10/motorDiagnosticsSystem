#pragma once
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SHT30_ADDR 0x44

static inline void sht30_read(float *temp, float *hum) {
    // 0x2400 is the command for High Repeatability, Clock Stretching Disabled
    uint8_t cmd[2] = {0x24, 0x00};
    i2c_master_write_to_device(I2C_MASTER_NUM, SHT30_ADDR, cmd, 2, pdMS_TO_TICKS(100));
    
    // Give the sensor 20ms to process the environment
    vTaskDelay(pdMS_TO_TICKS(20)); 

    uint8_t data[6];
    esp_err_t ret = i2c_master_read_from_device(I2C_MASTER_NUM, SHT30_ADDR, data, 6, pdMS_TO_TICKS(100));
    
    if (ret == ESP_OK) {
        uint16_t raw_temp = (data[0] << 8) | data[1];
        uint16_t raw_hum = (data[3] << 8) | data[4];

        // SHT30 datasheet formulas
        *temp = -45.0f + (175.0f * raw_temp / 65535.0f);
        *hum = 100.0f * raw_hum / 65535.0f;
    } else {
        *temp = 0.0f; // Fault state
        *hum = 0.0f;
    }
}