#include "uart.h"
#include "ring_buffer.h"

#include "stm32f4xx.h"

void uart_init(uint32_t baud)
{
    static uint8_t s_tx_buf[512], s_rx_buf[128];
    struct ring_buffer s_tx_rb, s_rx_rb;

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* set alternate function (0b10) for PA2 and PA3 */
    GPIOA->MODER &= ~((3U << (2U * 2U)) | (3U << (3U * 2U)));
    GPIOA->MODER |= ((2U << (2U * 2U)) | (2U << (3U * 2U)));

    /* set high speed (faster than fast speed) (0b11) for PA2 and PA3 */
    GPIOA->OSPEEDR &= ~((3U << (2U * 2U)) | (3U << (3U * 2U)));
    GPIOA->OSPEEDR |= ((3U << (2U * 2U)) | (3U << (3U * 2U)));

    // set pull-up (0b01) on PA3 (RX)
    GPIOA->PUPDR &= ~(3U << (3U * 2U));
    GPIOA->PUPDR |=  (1U << (3U * 2U));

    // set alternate function low register to 7 for PA2 and PA3
    GPIOA->AFR[0] &= ~((0xFU << (2U * 4U)) | (0xFU << (3U * 4U)));
    GPIOA->AFR[0] |=  ((7U << (2U * 4U)) | (7U << (3U * 4U)));
}
