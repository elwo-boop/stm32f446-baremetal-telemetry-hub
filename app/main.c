#include "rcc.h"
#include "timer.h"
#include "uart.h"
#include "spi.h"
#include "i2c.h"
#include "lsm6dsox.h"
#include "lps22hb.h"

#include <stdint.h>
#include <stdbool.h>

static void uart_put_str(const char *str)
{
    uint32_t len = 0U;
    while (str[len] != '\0')
        len++;

    (void)uart_write((const uint8_t *)str, len);
}

static void uart_put_u32(uint32_t val)
{
    char buf[11];
    uint32_t i = 0U;

    if (val == 0U) {
        buf[i++] = '0';
    } else {
        while (val > 0U) {
            buf[i++] = (char)('0' + (val % 10U));
            val /= 10U;
        }
        for (uint32_t j = 0U; j < (i / 2U); j++) {
            char tmp = buf[j];
            buf[j] = buf[i - 1U - j];
            buf[i - 1U - j] = tmp;
        }
    }

    (void)uart_write((const uint8_t *)buf, i);
}

static void uart_put_float_2dp(float val)
{
    if (val < 0.0f) {
        uart_put_str("-");
        val = -val;
    }

    uint32_t whole = (uint32_t)val;
    uint32_t frac = (uint32_t)((val - (float)whole) * 100.0f + 0.5f);

    if (frac >= 100U) {
        whole++;
        frac -= 100U;
    }

    uart_put_u32(whole);
    uart_put_str(".");

    if (frac < 10U)
        uart_put_str("0");
    uart_put_u32(frac);
}

int main(void)
{
    rcc_init_180mhz();
    timer_init();
    uart_init(UART_DEFAULT_BAUD);
    spi_init();
    i2c_init();
    bool imu_ok = lsm6dsox_init();
    bool baro_ok = lps22hb_init();

    uart_put_str("BOOT: IMU=");
    uart_put_str(imu_ok ? "OK" : "FAIL");
    uart_put_str(" BARO=");
    uart_put_str(baro_ok ? "OK" : "FAIL");
    uart_put_str("\r\n");

    uart_put_str("ms,ax,ay,az,gx,gy,gz,hpa,temp\r\n");

    uint32_t last_tick = timer_millis();
    bool imu_valid = false;
    bool baro_valid = false;

    while (1) {
        uint32_t now = timer_millis();
        if ((now - last_tick) >= 100U) {
            last_tick = now;

            struct lsm6dsox_data imu_data;
            struct lps22hb_data baro_data;

            if (imu_ok)
                imu_valid = lsm6dsox_read(&imu_data);

            if (baro_ok)
                baro_valid = lps22hb_read(&baro_data);

            uart_put_u32(now);
            uart_put_str(",");

            if (imu_valid) {
                uart_put_float_2dp(imu_data.ax_g);   uart_put_str(",");
                uart_put_float_2dp(imu_data.ay_g);   uart_put_str(",");
                uart_put_float_2dp(imu_data.az_g);   uart_put_str(",");
                uart_put_float_2dp(imu_data.gx_dps); uart_put_str(",");
                uart_put_float_2dp(imu_data.gy_dps); uart_put_str(",");
                uart_put_float_2dp(imu_data.gz_dps);
            } else {
                uart_put_str("0,0,0,0,0,0");
            }

            uart_put_str(",");

            if (baro_valid) {
                uart_put_float_2dp(baro_data.press_hpa); uart_put_str(",");
                uart_put_float_2dp(baro_data.temp_c);
            } else {
                uart_put_str("0,0");
            }

            uart_put_str("\r\n");
        }
    }

    return 0;
}
