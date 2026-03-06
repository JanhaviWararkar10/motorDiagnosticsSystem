# 1. Tells the system the minimum version of CMake required to build this.
cmake_minimum_required(VERSION 3.16.0)

# 2. Pulls in the massive library of ESP-IDF build rules from Espressif. 
# Without this line, the compiler wouldn't know what "ESP32" or "FreeRTOS" is.
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# 3. Names your overall project.
project(hall_sensor_analysis)