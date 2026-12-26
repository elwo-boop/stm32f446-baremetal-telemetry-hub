#include "spi.h"

#include "stm32f4xx.h"

void spi_init(void)
{
    uint32_t temp; 

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN;
    (void)RCC->AHB1ENR;

    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    (void)RCC->APB2ENR;

    temp = GPIOA->MODER;
    temp &= ~((3U << (5U * 2U)) | (3U << (6U * 2U)) | (3U << (7U * 2U)));
    temp |= ((2U << (5U * 2U)) | (2U << (6U * 2U)) | (2U << (7U * 2U)));
    GPIOA->MODER = temp;

    GPIOA->OSPEEDR |= ((3U << (5U * 2U)) | (3U << (6U * 2U)) | (3U << (7U * 2U)));
    
    temp = GPIOA->AFR[0];
    temp &= ~((0xFU << (5U * 4U)) | (0xFU << (6U * 4U)) | (0xFU << (7U * 4U)));
    temp |= ((5U << (5U * 4U)) | (5U << (6U * 4U)) | (5U << (7U * 4U)));
    GPIOA->AFR[0] = temp;

    /* configure chip select (CS) */
    temp = GPIOB->MODER;
    temp &= ~(3U << (6U * 2U));
    temp |= (1U << (6U * 2U));
    GPIOB->MODER = temp;

    GPIOB->OSPEEDR |= (3U << (6U * 2U));

    /* immediately drive PB6 HIGH to keep sensor deselected */
    GPIOB->BSRR = GPIO_BSRR_BS6;

    SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI | SPI_CR1_CPOL
        | SPI_CR1_CPHA | SPI_CR1_BR_1 | SPI_CR1_BR_0;

    /* SPE(nable) */
    SPI1->CR1 |= SPI_CR1_SPE;
}

void spi_cs_low(void)
{
    GPIOB->BSRR = GPIO_BSRR_BR6;
}

void spi_cs_high(void)
{
    while (SPI1->SR & SPI_SR_BSY) {}
    GPIOB->BSRR = GPIO_BSRR_BS6;
}

uint8_t spi_transfer(uint8_t tx_byte)
{
    while (!(SPI1->SR & SPI_SR_TXE)) {}
    /* reinterpret 16-bit DR as 8-bit to prevent a second byte SPI transfer */
    *(volatile uint8_t *)&SPI1->DR = tx_byte;
    /* RXNE is HIGH at 1 byte or 2 bytes (nothing in between) in RX buf */
    while (!(SPI1->SR & SPI_SR_RXNE)) {}

    return *(volatile uint8_t *)&SPI1->DR;
}

void spi_read_reg(uint8_t reg, uint8_t *buf, uint32_t len)
{
    spi_cs_low();
    /* b_7 is used to distinguish read(1)/write(0) */
    spi_transfer(reg | 0x80U);
    for (uint32_t i = 0U; i < len; i++) {
        buf[i] = spi_transfer(0x00U);
    }
    spi_cs_high(); 
}

void spi_write_reg(uint8_t reg, uint8_t val)
{
    spi_cs_low();
    /* b_7 is used to distinguish read(1)/write(0) */
    spi_transfer(reg & 0x7FU);
    spi_transfer(val);
    spi_cs_high();
}
