#ifndef RCC_H_
#define RCC_H_

#include <stdint.h>

#define RCC_SYSCLK_HZ 180000000UL
#define RCC_AHB_HZ 180000000UL
#define RCC_APB1_HZ 45000000UL
#define RCC_APB2_HZ 90000000UL

void rcc_init_180mhz(void);

#endif
