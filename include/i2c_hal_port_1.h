#ifndef I2C_HAL_H
#include <stdint.h>
#include <stdbool.h>
#include <esp_err.h>

#define I2C_SEND_STOP    true
#define I2C_SEND_NO_STOP false

void i2c_hal_init_port_1();
int32_t i2c_hal_read_port_1(void *handle, uint8_t address, uint8_t reg, uint8_t *buffer, uint16_t size);
int32_t i2c_hal_write_port_1(void *handle, uint8_t address, uint8_t reg, const uint8_t *buffer, uint16_t size);

// nfh_i2c_*_port_1: the interface of the older SCD41 sources
esp_err_t nfh_i2c_write_port_1(uint8_t address, uint8_t *buffer, uint8_t len, bool sendStop);
esp_err_t nfh_i2c_read_port_1(uint8_t address, uint8_t *buffer, uint8_t len);


#endif