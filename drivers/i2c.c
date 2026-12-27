#include "i2c.h"
#include "timer.h"

#include "stm32f446xx.h"

void i2c_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    (void)RCC->AHB1ENR;

    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC->APB1ENR;

    GPIOB->MODER &= ~((3U << (8U * 2U)) | (3U << (9U * 2U)));
    GPIOB->MODER |= ((2U << (8U * 2U)) | (2U << (9U * 2U)));

    GPIOB->AFR[1] &= ~((15U << (0U * 4U)) | (15U << (1U * 4U)));
    GPIOB->AFR[1] |= ((4U << (0U * 4U)) | (4U << (1U * 4U)));

    GPIOB->OTYPER |= ((1U << 8U) | (1U << 9U));

    GPIOB->OSPEEDR |= ((3U << (8U * 2U)) | (3U << (9U * 2U)));

    GPIOB->PUPDR &= ~((3U << (8U * 2U)) | (3U << (9U * 2U)));
    GPIOB->PUPDR |= ((1U << (8U * 2U)) | (1U << (9U * 2U)));

    /* pulse reset to clear any flags */
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    /* provide peripheral clock frequency (MHz) */
    I2C1->CR2 = 45U;

    /* set SCL = 100 kHz (standard mode, 50% duty cycle)
     * CCR = f_PCLK1 / (2 * f_SCL) = 45M / (2 * 100k) = 225 */
    I2C1->CCR = 225U;

    /* set number of ticks corresponding to ramp up time (1000 ns)
     * (1000n / 22.22n) = 45, 45 + 1 = 46 */
    I2C1->TRISE = 46U;

    I2C1->CR1 |= I2C_CR1_PE;
}

/* Helper method to prevent status checking while loops through read/write_reg. */
static bool wait_flag(volatile uint32_t *reg, uint32_t mask, bool set)
{
    uint32_t start = timer_millis();

    while (((*reg & mask) != 0) != set) {
        if ((timer_millis() - start) >= 5UL) {
            I2C1->CR1 |= I2C_CR1_STOP;
            return false;
        }
    }

    return true;
}

bool i2c_read_reg(uint8_t dev_addr, uint8_t reg, uint8_t *buf, uint32_t len)
{
    if (len == 0U) return true;
    if (!buf) return false;

    if (!wait_flag(&I2C1->SR2, I2C_SR2_BUSY, false)) return false;

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_flag(&I2C1->SR1, I2C_SR1_SB, true)) return false;

    /* b_7 - b_1 is addr, b_0 is write (0) */
    I2C1->DR = (uint8_t)(dev_addr << 1U);
    if (!wait_flag(&I2C1->SR1, I2C_SR1_ADDR, true)) return false; 
    /* is SR1 read necessary? I2C1->SR1 is read in wait_flag(). */
    (void)I2C1->SR1;
    (void)I2C1->SR2;
    
    if (!wait_flag(&I2C1->SR1, I2C_SR1_TXE, true)) return false;
    I2C1->DR = reg;

    if (!wait_flag(&I2C1->SR1, I2C_SR1_TXE, true)) return false;

    /* enable ACK to for incoming bytes */
    I2C1->CR1 |= I2C_CR1_ACK;

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_flag(&I2C1->SR1, I2C_SR1_SB, true)) return false;

    /* b_7 - b_1 is addr, b_0 is read (1) */
    I2C1->DR = (uint8_t)((dev_addr << 1U) | 1U);
    if (!wait_flag(&I2C1->SR1, I2C_SR1_ADDR, true)) return false; 

    if (len == 1U) {
        /* prevent race condition between byte transmittion and NACK/STOP */
        __disable_irq();
        I2C1->CR1 &= ~I2C_CR1_ACK;
        (void)I2C1->SR1;
        (void)I2C1->SR2; 
        I2C1->CR1 |= I2C_CR1_STOP;
        __enable_irq();

        if (!wait_flag(&I2C1->SR1, I2C_SR1_RXNE, true)) return false;
        *buf = (uint8_t)I2C1->DR;
    } else {
        (void)I2C1->SR1;
        (void)I2C1->SR2; 

        for (uint32_t i = 0U; i < len; i++) {
            if (i == (len - 1U)) {
                if (!wait_flag(&I2C1->SR1, I2C_SR1_RXNE, true)) return false;
                buf[i] = (uint8_t)I2C1->DR;
            } else if (i == (len - 2U)) {
                if (!wait_flag(&I2C1->SR1, I2C_SR1_RXNE, true)) return false;
                /* prevent race condition between byte transmittion and NACK/STOP */
                __disable_irq();
                I2C1->CR1 &= ~I2C_CR1_ACK;
                I2C1->CR1 |= I2C_CR1_STOP;
                buf[i] = (uint8_t)I2C1->DR;
                __enable_irq();
            } else {
                if (!wait_flag(&I2C1->SR1, I2C_SR1_RXNE, true)) return false;
                buf[i] = (uint8_t)I2C1->DR;
            }
        }
    }

    return true;
}

bool i2c_write_reg(uint8_t dev_addr, uint8_t reg, uint8_t val)
{
    if (!wait_flag(&I2C1->SR2, I2C_SR2_BUSY, false)) return false;

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_flag(&I2C1->SR1, I2C_SR1_SB, true)) return false;

    /* b_7 - b_1 is addr, b_0 is 0 (write) */
    I2C1->DR = (uint8_t)(dev_addr << 1U);
    if (!wait_flag(&I2C1->SR1, I2C_SR1_ADDR, true)) return false;
    /* is SR1 read necessary? I2C1->SR1 is read in wait_flag(). */
    (void)I2C1->SR1;
    (void)I2C1->SR2;

    if (!wait_flag(&I2C1->SR1, I2C_SR1_TXE, true)) return false;
    I2C1->DR = reg;

    if (!wait_flag(&I2C1->SR1, I2C_SR1_TXE, true)) return false;
    I2C1->DR = val;

    if (!wait_flag(&I2C1->SR1, I2C_SR1_BTF, true)) return false;

    I2C1->CR1 |= I2C_CR1_STOP;

    return true;
}
