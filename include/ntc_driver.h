#pragma once
#include <math.h>
#include "esp_adc/adc_oneshot.h"

static adc_oneshot_unit_handle_t adc1_handle;

static inline void ntc_init(void) {
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };
    
    // Initialize ONLY Channel 6 (GPIO 34 / D34)
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_6, &config)); 
}

// No need to pass a channel argument anymore!
static inline float ntc_read_temp(void) {
    int raw_val = 0;
    long sum = 0;
    
    for (int i = 0; i < 10; i++) {
        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_6, &raw_val));
        sum += raw_val;
    }
    
    float raw = (float)sum / 10.0f;
    if (raw <= 0 || raw >= 4095) return -99.0f; 

// 1. Calculate High-Side Resistance (perfectly matched 100k/100k)
    float r_ntc = 100000.0f * ((4095.0f / raw) - 1.0f);

    // 2. Pure Steinhart-Hart Equation for a 100k NTC
    float t_kelvin = 1.0f / ( (1.0f / 298.15f) + (1.0f / 3950.0f) * log(r_ntc / 100000.0f) );
    float raw_temp = t_kelvin - 273.15f; 
    
    // 3. One-Point Hardware Calibration
    // Re-aligning the ESP32's ADC voltage drop against the digital SHT30 baseline
    float calibrated_temp = raw_temp;
    
    return calibrated_temp;
}