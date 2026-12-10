#include "stm32f4xx.h"

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    __DSB();

    GPIOA->MODER &= ~(3U << (5U * 2U)); // clear bits [11:10]
    GPIOA->MODER |= (1U << (5U * 2U)); // set bits [11:10] to 0b01

    while (1) {

    }

    GPIOA->BSRR = GPIO_BSRR_BS5;
    GPIOA->BSRR = GPIO_BSRR_BR5;
}
