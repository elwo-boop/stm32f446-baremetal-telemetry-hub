#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stdbool.h>

void i2c_init(void);
bool i2c_write_reg(uint8_t dev_addr, uint8_t reg, uint8_t val);
bool i2c_read_reg(uint8_t dev_addr, uint8_t reg, uint8_t *buf, uint32_t len);

#endif
