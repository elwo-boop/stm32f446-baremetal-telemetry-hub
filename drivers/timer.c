#include "timer.h"
#include "rcc.h"

#include "stm32f446xx.h"

static volatile uint32_t s_ms_ticks = 0UL;

void SysTick_Handler(void)
{
    s_ms_ticks++;
}

void timer_init(void)
{
    SysTick->LOAD = (RCC_SYSCLK_HZ / 1000UL) - 1UL;
    SysTick->VAL = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk
                    | SysTick_CTRL_ENABLE_Msk;

    DCB->DEMCR |= DCB_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0UL;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t timer_millis(void)
{
    return s_ms_ticks;
}

void timer_delay_ms(uint32_t ms)
{
    uint32_t start = timer_millis();
    while ((timer_millis() - start) < ms) {}
}

uint32_t timer_cycles(void)
{
    return DWT->CYCCNT;
}
