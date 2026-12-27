#ifndef LSM6DSOX_H
#define LSM6DSOX_H

#define LSM6DSOX_REG_WHO_AM_I 0x0FU
#define LSM6DSOX_VAL_WHO_AM_I 0x6CU
#define LSM6DSOX_REG_CTRL1_XL 0x10U
#define LSM6DSOX_REG_CTRL2_G 0x11U
#define LSM6DSOX_REG_CTRL3_C 0x12U 
#define LSM6DSOX_REG_OUTX_L_G 0x22U

#include <stdint.h>
#include <stdbool.h>

struct lsm6dsox_data {
    int16_t ax_raw, ay_raw, az_raw;
    int16_t gx_raw, gy_raw, gz_raw;
    float ax_g, ay_g, az_g;
    float gx_dps, gy_dps, gz_dps;
};

bool lsm6dsox_init(void);
bool lsm6dsox_read(struct lsm6dsox_data *out);

#endif
