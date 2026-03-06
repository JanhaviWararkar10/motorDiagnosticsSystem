#pragma once

static inline const char* evaluate_anomalies(float ntc, float sht_temp, float hum) {
    if(ntc > 150.0f) return "ERR_COIL_HOT";
    if(sht_temp > 85.0f) return "ERR_STATOR_HOT";
    if(hum > 85.0f) return "ERR_MOISTURE";

    return "OK";
}