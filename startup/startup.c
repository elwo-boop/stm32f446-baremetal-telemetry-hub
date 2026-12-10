#include <stdint.h>

#include "stm32f4xx.h"

#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

extern int main(void);

void Default_Handler(void)
{
    while(1) {
        __NOP();
    } /* attach GDB, inspect IPSR reg to find which IRQ fired */
}

void Reset_Handler(void)
{
    /* copy .data words from LMA to VMA */
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    /* zero-initialize .bss words */
    uint32_t *bss = &_sbss;
    while (bss < &_ebss) {
        *bss++ = 0U;
    }

    SCB->CPACR |= (0xFU << 20);
    __DSB();
    __ISB();

    main();

    while (1) {
        __NOP();
    }
}

/* Cortex-M4 Core Interrupts */
void NMI_Handler(void) WEAK_DEFAULT;
void HardFault_Handler(void) WEAK_DEFAULT;
void MemManage_Handler(void) WEAK_DEFAULT;
void BusFault_Handler(void) WEAK_DEFAULT;
void UsageFault_Handler(void) WEAK_DEFAULT;
void SVC_Handler(void) WEAK_DEFAULT;
void DebugMon_Handler(void) WEAK_DEFAULT;
void PendSV_Handler(void) WEAK_DEFAULT;
void SysTick_Handler(void) WEAK_DEFAULT;

/* STM32F446xx Peripheral Interrupts */
void WWDG_IRQHandler(void) WEAK_DEFAULT;
void PVD_IRQHandler(void) WEAK_DEFAULT;
void TAMP_STAMP_IRQHandler(void) WEAK_DEFAULT;
void RTC_WKUP_IRQHandler(void) WEAK_DEFAULT;
void FLASH_IRQHandler(void) WEAK_DEFAULT;
void RCC_IRQHandler(void) WEAK_DEFAULT;
void EXTI0_IRQHandler(void) WEAK_DEFAULT;
void EXTI1_IRQHandler(void) WEAK_DEFAULT;
void EXTI2_IRQHandler(void) WEAK_DEFAULT;
void EXTI3_IRQHandler(void) WEAK_DEFAULT;
void EXTI4_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream0_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream1_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream2_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream3_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream4_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream5_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream6_IRQHandler(void) WEAK_DEFAULT;
void ADC_IRQHandler(void) WEAK_DEFAULT;
void CAN1_TX_IRQHandler(void) WEAK_DEFAULT;
void CAN1_RX0_IRQHandler(void) WEAK_DEFAULT;
void CAN1_RX1_IRQHandler(void) WEAK_DEFAULT;
void CAN1_SCE_IRQHandler(void) WEAK_DEFAULT;
void EXTI9_5_IRQHandler(void) WEAK_DEFAULT;
void TIM1_BRK_TIM9_IRQHandler(void) WEAK_DEFAULT;
void TIM1_UP_TIM10_IRQHandler(void) WEAK_DEFAULT;
void TIM1_TRG_COM_TIM11_IRQHandler(void) WEAK_DEFAULT;
void TIM1_CC_IRQHandler(void) WEAK_DEFAULT;
void TIM2_IRQHandler(void) WEAK_DEFAULT;
void TIM3_IRQHandler(void) WEAK_DEFAULT;
void TIM4_IRQHandler(void) WEAK_DEFAULT;
void I2C1_EV_IRQHandler(void) WEAK_DEFAULT;
void I2C1_ER_IRQHandler(void) WEAK_DEFAULT;
void I2C2_EV_IRQHandler(void) WEAK_DEFAULT;
void I2C2_ER_IRQHandler(void) WEAK_DEFAULT;
void SPI1_IRQHandler(void) WEAK_DEFAULT;
void SPI2_IRQHandler(void) WEAK_DEFAULT;
void USART1_IRQHandler(void) WEAK_DEFAULT;
void USART2_IRQHandler(void) WEAK_DEFAULT;
void USART3_IRQHandler(void) WEAK_DEFAULT;
void EXTI15_10_IRQHandler(void) WEAK_DEFAULT;
void RTC_Alarm_IRQHandler(void) WEAK_DEFAULT;
void OTG_FS_WKUP_IRQHandler(void) WEAK_DEFAULT;
void TIM8_BRK_TIM12_IRQHandler(void) WEAK_DEFAULT;
void TIM8_UP_TIM13_IRQHandler(void) WEAK_DEFAULT;
void TIM8_TRG_COM_TIM14_IRQHandler(void) WEAK_DEFAULT;
void TIM8_CC_IRQHandler(void) WEAK_DEFAULT;
void DMA1_Stream7_IRQHandler(void) WEAK_DEFAULT;
void FMC_IRQHandler(void) WEAK_DEFAULT;
void SDIO_IRQHandler(void) WEAK_DEFAULT;
void TIM5_IRQHandler(void) WEAK_DEFAULT;
void SPI3_IRQHandler(void) WEAK_DEFAULT;
void UART4_IRQHandler(void) WEAK_DEFAULT;
void UART5_IRQHandler(void) WEAK_DEFAULT;
void TIM6_DAC_IRQHandler(void) WEAK_DEFAULT;
void TIM7_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream0_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream1_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream2_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream3_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream4_IRQHandler(void) WEAK_DEFAULT;
void CAN2_TX_IRQHandler(void) WEAK_DEFAULT;
void CAN2_RX0_IRQHandler(void) WEAK_DEFAULT;
void CAN2_RX1_IRQHandler(void) WEAK_DEFAULT;
void CAN2_SCE_IRQHandler(void) WEAK_DEFAULT;
void OTG_FS_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream5_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream6_IRQHandler(void) WEAK_DEFAULT;
void DMA2_Stream7_IRQHandler(void) WEAK_DEFAULT;
void USART6_IRQHandler(void) WEAK_DEFAULT;
void I2C3_EV_IRQHandler(void) WEAK_DEFAULT;
void I2C3_ER_IRQHandler(void) WEAK_DEFAULT;
void OTG_HS_EP1_OUT_IRQHandler(void) WEAK_DEFAULT;
void OTG_HS_EP1_IN_IRQHandler(void) WEAK_DEFAULT;
void OTG_HS_WKUP_IRQHandler(void) WEAK_DEFAULT;
void OTG_HS_IRQHandler(void) WEAK_DEFAULT;
void DCMI_IRQHandler(void) WEAK_DEFAULT;
void FPU_IRQHandler(void) WEAK_DEFAULT;
void SPI4_IRQHandler(void) WEAK_DEFAULT;
void SAI1_IRQHandler(void) WEAK_DEFAULT;
void SAI2_IRQHandler(void) WEAK_DEFAULT;
void QUADSPI_IRQHandler(void) WEAK_DEFAULT;
void CEC_IRQHandler(void) WEAK_DEFAULT;
void SPDIF_RX_IRQHandler(void) WEAK_DEFAULT;
void FMPI2C1_EV_IRQHandler(void) WEAK_DEFAULT;
void FMPI2C1_ER_IRQHandler(void) WEAK_DEFAULT;

__attribute__((section(".isr_vector")))
const uint32_t vector_table[113] = {
    /* Cortex-M4 Core Exceptions (Indices 0..15) */
    [0]                         = (uint32_t)&_estack,
    [1]                         = (uint32_t)Reset_Handler,
    [2]                         = (uint32_t)NMI_Handler,
    [3]                         = (uint32_t)HardFault_Handler,
    [4]                         = (uint32_t)MemManage_Handler,
    [5]                         = (uint32_t)BusFault_Handler,
    [6]                         = (uint32_t)UsageFault_Handler,
    /* handlers 7..10 reserved by ARM -> initialized to 0 */
    [11]                        = (uint32_t)SVC_Handler,
    [12]                        = (uint32_t)DebugMon_Handler,
    /* handler 13 reserved by ARM -> initialized to 0 */
    [14]                        = (uint32_t)PendSV_Handler,
    [15]                        = (uint32_t)SysTick_Handler,

    /* STM32F446xx Peripheral IRQs (Indices 16..112) */
    [16 + WWDG_IRQn]               = (uint32_t)WWDG_IRQHandler,
    [16 + PVD_IRQn]                = (uint32_t)PVD_IRQHandler,
    [16 + TAMP_STAMP_IRQn]         = (uint32_t)TAMP_STAMP_IRQHandler,
    [16 + RTC_WKUP_IRQn]           = (uint32_t)RTC_WKUP_IRQHandler,
    [16 + FLASH_IRQn]              = (uint32_t)FLASH_IRQHandler,
    [16 + RCC_IRQn]                = (uint32_t)RCC_IRQHandler,
    [16 + EXTI0_IRQn]              = (uint32_t)EXTI0_IRQHandler,
    [16 + EXTI1_IRQn]              = (uint32_t)EXTI1_IRQHandler,
    [16 + EXTI2_IRQn]              = (uint32_t)EXTI2_IRQHandler,
    [16 + EXTI3_IRQn]              = (uint32_t)EXTI3_IRQHandler,
    [16 + EXTI4_IRQn]              = (uint32_t)EXTI4_IRQHandler,
    [16 + DMA1_Stream0_IRQn]       = (uint32_t)DMA1_Stream0_IRQHandler,
    [16 + DMA1_Stream1_IRQn]       = (uint32_t)DMA1_Stream1_IRQHandler,
    [16 + DMA1_Stream2_IRQn]       = (uint32_t)DMA1_Stream2_IRQHandler,
    [16 + DMA1_Stream3_IRQn]       = (uint32_t)DMA1_Stream3_IRQHandler,
    [16 + DMA1_Stream4_IRQn]       = (uint32_t)DMA1_Stream4_IRQHandler,
    [16 + DMA1_Stream5_IRQn]       = (uint32_t)DMA1_Stream5_IRQHandler,
    [16 + DMA1_Stream6_IRQn]       = (uint32_t)DMA1_Stream6_IRQHandler,
    [16 + ADC_IRQn]                = (uint32_t)ADC_IRQHandler,
    [16 + CAN1_TX_IRQn]            = (uint32_t)CAN1_TX_IRQHandler,
    [16 + CAN1_RX0_IRQn]           = (uint32_t)CAN1_RX0_IRQHandler,
    [16 + CAN1_RX1_IRQn]           = (uint32_t)CAN1_RX1_IRQHandler,
    [16 + CAN1_SCE_IRQn]           = (uint32_t)CAN1_SCE_IRQHandler,
    [16 + EXTI9_5_IRQn]            = (uint32_t)EXTI9_5_IRQHandler,
    [16 + TIM1_BRK_TIM9_IRQn]      = (uint32_t)TIM1_BRK_TIM9_IRQHandler,
    [16 + TIM1_UP_TIM10_IRQn]      = (uint32_t)TIM1_UP_TIM10_IRQHandler,
    [16 + TIM1_TRG_COM_TIM11_IRQn] = (uint32_t)TIM1_TRG_COM_TIM11_IRQHandler,
    [16 + TIM1_CC_IRQn]            = (uint32_t)TIM1_CC_IRQHandler,
    [16 + TIM2_IRQn]               = (uint32_t)TIM2_IRQHandler,
    [16 + TIM3_IRQn]               = (uint32_t)TIM3_IRQHandler,
    [16 + TIM4_IRQn]               = (uint32_t)TIM4_IRQHandler,
    [16 + I2C1_EV_IRQn]            = (uint32_t)I2C1_EV_IRQHandler,
    [16 + I2C1_ER_IRQn]            = (uint32_t)I2C1_ER_IRQHandler,
    [16 + I2C2_EV_IRQn]            = (uint32_t)I2C2_EV_IRQHandler,
    [16 + I2C2_ER_IRQn]            = (uint32_t)I2C2_ER_IRQHandler,
    [16 + SPI1_IRQn]               = (uint32_t)SPI1_IRQHandler,
    [16 + SPI2_IRQn]               = (uint32_t)SPI2_IRQHandler,
    [16 + USART1_IRQn]             = (uint32_t)USART1_IRQHandler,
    [16 + USART2_IRQn]             = (uint32_t)USART2_IRQHandler,
    [16 + USART3_IRQn]             = (uint32_t)USART3_IRQHandler,
    [16 + EXTI15_10_IRQn]          = (uint32_t)EXTI15_10_IRQHandler,
    [16 + RTC_Alarm_IRQn]          = (uint32_t)RTC_Alarm_IRQHandler,
    [16 + OTG_FS_WKUP_IRQn]        = (uint32_t)OTG_FS_WKUP_IRQHandler,
    [16 + TIM8_BRK_TIM12_IRQn]     = (uint32_t)TIM8_BRK_TIM12_IRQHandler,
    [16 + TIM8_UP_TIM13_IRQn]     = (uint32_t)TIM8_UP_TIM13_IRQHandler,
    [16 + TIM8_TRG_COM_TIM14_IRQn] = (uint32_t)TIM8_TRG_COM_TIM14_IRQHandler,
    [16 + TIM8_CC_IRQn]            = (uint32_t)TIM8_CC_IRQHandler,
    [16 + DMA1_Stream7_IRQn]       = (uint32_t)DMA1_Stream7_IRQHandler,
    [16 + FMC_IRQn]                = (uint32_t)FMC_IRQHandler,
    [16 + SDIO_IRQn]               = (uint32_t)SDIO_IRQHandler,
    [16 + TIM5_IRQn]               = (uint32_t)TIM5_IRQHandler,
    [16 + SPI3_IRQn]               = (uint32_t)SPI3_IRQHandler,
    [16 + UART4_IRQn]              = (uint32_t)UART4_IRQHandler,
    [16 + UART5_IRQn]              = (uint32_t)UART5_IRQHandler,
    [16 + TIM6_DAC_IRQn]           = (uint32_t)TIM6_DAC_IRQHandler,
    [16 + TIM7_IRQn]               = (uint32_t)TIM7_IRQHandler,
    [16 + DMA2_Stream0_IRQn]       = (uint32_t)DMA2_Stream0_IRQHandler,
    [16 + DMA2_Stream1_IRQn]       = (uint32_t)DMA2_Stream1_IRQHandler,
    [16 + DMA2_Stream2_IRQn]       = (uint32_t)DMA2_Stream2_IRQHandler,
    [16 + DMA2_Stream3_IRQn]       = (uint32_t)DMA2_Stream3_IRQHandler,
    [16 + DMA2_Stream4_IRQn]       = (uint32_t)DMA2_Stream4_IRQHandler,
    [16 + CAN2_TX_IRQn]            = (uint32_t)CAN2_TX_IRQHandler,
    [16 + CAN2_RX0_IRQn]           = (uint32_t)CAN2_RX0_IRQHandler,
    [16 + CAN2_RX1_IRQn]           = (uint32_t)CAN2_RX1_IRQHandler,
    [16 + CAN2_SCE_IRQn]           = (uint32_t)CAN2_SCE_IRQHandler,
    [16 + OTG_FS_IRQn]             = (uint32_t)OTG_FS_IRQHandler,
    [16 + DMA2_Stream5_IRQn]       = (uint32_t)DMA2_Stream5_IRQHandler,
    [16 + DMA2_Stream6_IRQn]       = (uint32_t)DMA2_Stream6_IRQHandler,
    [16 + DMA2_Stream7_IRQn]       = (uint32_t)DMA2_Stream7_IRQHandler,
    [16 + USART6_IRQn]             = (uint32_t)USART6_IRQHandler,
    [16 + I2C3_EV_IRQn]            = (uint32_t)I2C3_EV_IRQHandler,
    [16 + I2C3_ER_IRQn]            = (uint32_t)I2C3_ER_IRQHandler,
    [16 + OTG_HS_EP1_OUT_IRQn]     = (uint32_t)OTG_HS_EP1_OUT_IRQHandler,
    [16 + OTG_HS_EP1_IN_IRQn]      = (uint32_t)OTG_HS_EP1_IN_IRQHandler,
    [16 + OTG_HS_WKUP_IRQn]        = (uint32_t)OTG_HS_WKUP_IRQHandler,
    [16 + OTG_HS_IRQn]             = (uint32_t)OTG_HS_IRQHandler,
    [16 + DCMI_IRQn]               = (uint32_t)DCMI_IRQHandler,
    [16 + FPU_IRQn]                = (uint32_t)FPU_IRQHandler,
    [16 + SPI4_IRQn]               = (uint32_t)SPI4_IRQHandler,
    [16 + SAI1_IRQn]               = (uint32_t)SAI1_IRQHandler,
    [16 + SAI2_IRQn]               = (uint32_t)SAI2_IRQHandler,
    [16 + QUADSPI_IRQn]            = (uint32_t)QUADSPI_IRQHandler,
    [16 + CEC_IRQn]                = (uint32_t)CEC_IRQHandler,
    [16 + SPDIF_RX_IRQn]           = (uint32_t)SPDIF_RX_IRQHandler,
    [16 + FMPI2C1_EV_IRQn]         = (uint32_t)FMPI2C1_EV_IRQHandler,
    [16 + FMPI2C1_ER_IRQn]         = (uint32_t)FMPI2C1_ER_IRQHandler,
};
