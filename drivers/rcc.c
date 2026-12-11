#include "rcc.h"
#include "stm32f446xx.h"

void rcc_init_180mhz(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    (void)RCC->APB1ENR;
    PWR->CR |= PWR_CR_VOS;

    /* enable external clock circuity and bypass internal oscillator */
    RCC->CR |= (RCC_CR_HSEON | RCC_CR_HSEBYP);
    while (!(RCC->CR & RCC_CR_HSERDY)) {}

    /* phase-locked loop configuration register */
    RCC->PLLCFGR = RCC_PLLCFGR_PLLSRC_HSE
                    | (4U << RCC_PLLCFGR_PLLM_Pos)
                    | (180U << RCC_PLLCFGR_PLLN_Pos)
                    | (0U << RCC_PLLCFGR_PLLP_Pos)
                    | (8U << RCC_PLLCFGR_PLLQ_Pos)
                    | (2U << RCC_PLLCFGR_PLLR_Pos);

    /* enable PLL and poll ready */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) {}

    /* enable overdrive mode and poll ready */
    PWR->CR |= PWR_CR_ODEN;
    while (!(PWR->CSR & PWR_CSR_ODRDY)) {}

    PWR->CR |= PWR_CR_ODSWEN;
    while (!(PWR->CSR & PWR_CSR_ODSWRDY)) {}

    /* enable flash acceleration features and flash access time */
    FLASH->ACR = (FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN
                    | FLASH_ACR_LATENCY_5WS);
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_5WS) {}

    /* RCC clock configuration, poll ready */
    RCC->CFGR &= ~(RCC_CFGR_SW | RCC_CFGR_HPRE | RCC_CFGR_PPRE1
                    | RCC_CFGR_PPRE2);
    RCC->CFGR |= (RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV4 | RCC_CFGR_PPRE2_DIV2
                    | RCC_CFGR_SW_PLL);
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {}
}
