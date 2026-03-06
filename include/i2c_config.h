#pragma once
#include "driver/i2c.h"

// --- I2C0: MASTER (For SHT30 Sensor) ---
#define I2C_MASTER_SCL_IO 22
#define I2C_MASTER_SDA_IO 21
#define I2C_MASTER_NUM I2C_NUM_0
#define I2C_MASTER_FREQ_HZ 100000

// --- I2C1: SLAVE (To communicate with Raspberry Pi) ---
#define I2C_SLAVE_SCL_IO 18
#define I2C_SLAVE_SDA_IO 19
#define I2C_SLAVE_NUM I2C_NUM_1
#define ESP_SLAVE_ADDR 0x32 // The RPi will ping this address

static inline esp_err_t i2c_master_init(void) {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    return i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);
}

static inline esp_err_t i2c_slave_init(void) {
    i2c_config_t conf_slave = {
        .mode = I2C_MODE_SLAVE,
        .sda_io_num = I2C_SLAVE_SDA_IO,
        .scl_io_num = I2C_SLAVE_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .slave.addr_10bit_en = 0,
        .slave.slave_addr = ESP_SLAVE_ADDR, 
    };
    i2c_param_config(I2C_SLAVE_NUM, &conf_slave);
    
    // Install driver with RX and TX buffers of 256 bytes
    return i2c_driver_install(I2C_SLAVE_NUM, conf_slave.mode, 256, 256, 0);
}