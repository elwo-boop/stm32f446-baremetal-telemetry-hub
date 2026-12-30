#ifndef LPS22HB_H
#define LPS22HB_H

#define LPS22HB_I2C_ADDR 0x5D /* SA0 is high on Adafruit breakout */
#define LPS22HB_REG_WHO_AM_I 0x0FU
#define LPS22HB_VAL_WHO_AM_I 0xB1U
#define LPS22HB_REG_CTRL1 0x10U
#define LPS22HB_REG_PRESS_OUT_XL 0x28U

#include <stdint.h>
#include <stdbool.h>

struct lps22hb_data {
    int32_t press_raw;
    int16_t temp_raw;
    float press_hpa;
    float temp_c;
};

bool lps22hb_init(void);
bool lps22hb_read(struct lps22hb_data *out);

#endif
