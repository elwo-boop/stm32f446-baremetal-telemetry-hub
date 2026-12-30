#ifndef UART_H
#define UART_H

#define UART_DEFAULT_BAUD 115200

#include <stdint.h>
#include <stdbool.h>

void uart_init(uint32_t baud);
uint32_t uart_write(const uint8_t *data, uint32_t len);
bool uart_read_byte(uint8_t *out);
void uart_print(const char *str);

#endif
