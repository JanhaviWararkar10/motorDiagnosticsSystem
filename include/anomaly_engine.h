#pragma once

static inline const char* evaluate_system_state(float temperature_ntc, float sht_temp, float sht_humidity) {
    // 1. Stator (SHT30) Limits - Max 125°C
    if (sht_temp > 125.0f) return "SHUTDOWN (Stator Over 125C)";
    if (sht_temp > 100.0f) return "WARNING (Stator Temperature High)";

    // 2. Coil (NTC) Limits - Max 150°C
    if (temperature_ntc > 150.0f) return "SHUTDOWN (Coil Over 150C)";
    if (temperature_ntc > 120.0f) return "WARNING (Coil High)";
    if (temperature_ntc > 80.0f) return "WARNING (Motor Heating)";

    // 3. Humidity Limits
    if (sht_humidity > 85.0f) return "ERR_MOISTURE_INGRESS_DETECTED";

    return "NORMAL";
}