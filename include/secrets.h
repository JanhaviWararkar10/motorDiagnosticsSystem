#pragma once

// --- Wi-Fi Credentials ---
#define WIFI_SSID "Electric hub"
#define WIFI_PASS "R&D@2024"

// --- InfluxDB Cloud Credentials ---
#define INFLUX_URL "https://us-east-1-1.aws.cloud2.influxdata.com"
#define INFLUX_TOKEN "CtgAmJtqPfWIabHbOQbjLlVFSQ6-u0zzfQ5x4aeapnYgP23qHT37sGcjw-0opD4SFyIvVS4LzXgsB6J9f89aBg=="
#define INFLUX_ORG "6c5bacfa484fc2d1"
#define INFLUX_BUCKET "motor_telemetry"

// The exact API endpoint path required by InfluxDB v2
#define INFLUX_POST_PATH "/api/v2/write?org=" INFLUX_ORG "&bucket=" INFLUX_BUCKET "&precision=s"