#pragma once
#include <math.h>
#include "esp_adc/adc_oneshot.h"

// Pin 35 maps to ADC1 Channel 7
#define NTC_ADC_CHAN ADC_CHANNEL_7

static adc_oneshot_unit_handle_t adc1_handle;

static inline void ntc_init(void) {
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
    };
    adc_oneshot_new_unit(&init_config, &adc1_handle);

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12, // Attenuation for 3.3V range
    };
    adc_oneshot_config_channel(adc1_handle, NTC_ADC_CHAN, &config);
}

static inline float ntc_read_temp(void) {
    int raw_val = 0;
    long sum = 0;
    
    for(int i = 0; i < 10; i++) {
        adc_oneshot_read(adc1_handle, NTC_ADC_CHAN, &raw_val);
        sum += raw_val;
    }
    float raw = sum / 10.0f;
    
    if (raw < 1.0f) raw = 1.0f;
    if (raw > 4094.0f) raw = 4094.0f;

    float r = 10000.0f * ((4095.0f / raw) - 1.0f);
    float t = logf(r / 100000.0f);
    t = 1.0f / (0.003354016f + t / 3950.0f);
    t -= 273.15f;

    return t;
}