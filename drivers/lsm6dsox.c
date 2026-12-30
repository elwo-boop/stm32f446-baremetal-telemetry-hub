#include "lsm6dsox.h"
#include "spi.h"

#include "stm32f4xx.h"

bool lsm6dsox_init(void)
{
    uint8_t who_this = (uint8_t)(~LSM6DSOX_VAL_WHO_AM_I);
    spi_read_reg(LSM6DSOX_REG_WHO_AM_I, &who_this, 1U);
 
    if (who_this != LSM6DSOX_VAL_WHO_AM_I) return false;

    spi_write_reg(LSM6DSOX_REG_CTRL3_C, 0x44);
    spi_write_reg(LSM6DSOX_REG_CTRL1_XL, 0x40);
    spi_write_reg(LSM6DSOX_REG_CTRL2_G, 0x40);
    
    return true;
}

bool lsm6dsox_read(struct lsm6dsox_data *out)
{
    if (!out) return false;

    uint8_t raw[12] = {0};

    spi_read_reg(LSM6DSOX_REG_OUTX_L_G, raw, sizeof(raw));

    /* sensor stores in little endian */
    out->gx_raw = (int16_t)((uint16_t)raw[0] | ((uint16_t)raw[1] << 8U));
    out->gy_raw = (int16_t)((uint16_t)raw[2] | ((uint16_t)raw[3] << 8U));
    out->gz_raw = (int16_t)((uint16_t)raw[4] | ((uint16_t)raw[5] << 8U));
    out->ax_raw = (int16_t)((uint16_t)raw[6] | ((uint16_t)raw[7] << 8U));
    out->ay_raw = (int16_t)((uint16_t)raw[8] | ((uint16_t)raw[9] << 8U));
    out->az_raw = (int16_t)((uint16_t)raw[10] | ((uint16_t)raw[11] << 8U));

    out->gx_dps = (out->gx_raw) * .00875f;
    out->gy_dps = (out->gy_raw) * .00875f;
    out->gz_dps = (out->gz_raw) * .00875f;
    out->ax_g = (out->ax_raw) * 0.000061f;
    out->ay_g = (out->ay_raw) * 0.000061f;
    out->az_g = (out->az_raw) * 0.000061f;

    return true;
}
