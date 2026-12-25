#ifndef SPI_H
#define SPI_H

#include <stdint.h>

void spi_init(void);
void spi_cs_low(void);
void spi_cs_high(void);
uint8_t spi_transfer(uint8_t tx_byte);
void spi_read_reg(uint8_t reg, uint8_t *buf, uint32_t len);
void spi_write_reg(uint8_t reg, uint8_t val);

#endif
