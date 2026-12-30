#include "uart.h"
#include "rcc.h"
#include "ring_buffer.h"

#include "stm32f4xx.h"

static uint8_t s_tx_buf[512], s_rx_buf[128];
struct ring_buffer s_tx_rb, s_rx_rb;

void uart_init(uint32_t baud)
{
    rb_init(&s_tx_rb, s_tx_buf, sizeof(s_tx_buf));
    rb_init(&s_rx_rb, s_rx_buf, sizeof(s_rx_buf));

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;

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


    USART2->BRR = (RCC_APB1_HZ + (baud / 2U)) / baud;
    USART2->CR1 = USART_CR1_RXNEIE | USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
    
    NVIC_SetPriority(USART2_IRQn, 5U);
    NVIC_EnableIRQ(USART2_IRQn);
}

uint32_t uart_write(const uint8_t *data, uint32_t len)
{
    if (!data || len == 0U)
        return 0U;
    
    uint32_t written = 0U;
    while (written < len) {
        if (!rb_push(&s_tx_rb, data[written]))
            break;
        written++;
    }
    
    if (written > 0U)
        USART2->CR1 |= USART_CR1_TXEIE;

    return written;
}

void USART2_IRQHandler(void)
{
    uint32_t sr = USART2->SR;

    /* handle byte in RX DR */
    if ((sr & USART_SR_RXNE) != 0U) {
        uint8_t byte = (uint8_t)(USART2->DR & 0xFFU);
        (void)rb_push(&s_rx_rb, byte);
    }

    /* TX DR empty and TXE interrupt enabled */
    if (((sr & USART_SR_TXE) != 0U) && ((USART2->CR1 & USART_CR1_TXEIE) != 0U)) {
        uint8_t byte = 0U;
        if (rb_pop(&s_tx_rb, &byte)) {
            USART2->DR = byte;
        } else {
            /* ring buffer is empty, so disable TXEIE */
            USART2->CR1 &= ~USART_CR1_TXEIE;
        }
    }
}
