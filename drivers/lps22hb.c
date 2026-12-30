#include "lps22hb.h"
#include "i2c.h"

bool lps22hb_init(void)
{
    uint8_t who_this = 0;
    if (!i2c_read_reg(LPS22HB_I2C_ADDR, LPS22HB_REG_WHO_AM_I, &who_this, 1U))
        return false;

    if (who_this != LPS22HB_VAL_WHO_AM_I) return false;

    if (!i2c_write_reg(LPS22HB_I2C_ADDR, LPS22HB_REG_CTRL1, 0x32))
        return false;

    return true;
}

bool lps22hb_read(struct lps22hb_data *out)
{
    if (!out) return false;

    uint8_t raw[5];

    if (!i2c_read_reg(LPS22HB_I2C_ADDR, LPS22HB_REG_PRESS_OUT_XL, raw, sizeof(raw)))
        return false;

    out->press_raw = (int32_t)((uint32_t)raw[0] 
            | ((uint32_t)raw[1] << 8U) | ((uint32_t)raw[2] << 16U));
    out->temp_raw = (int16_t)((uint16_t)raw[3] | ((uint16_t)raw[4] << 8U));
    out->press_hpa = out->press_raw / 4096.0f;
    out->temp_c = out->temp_raw / 100.0f;

    return true;
}
