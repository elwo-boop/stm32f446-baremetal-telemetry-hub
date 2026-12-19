#include "timer.h"
#include "rcc.h"

#include "stm32f446xx.h"

int main(void)
{
    rcc_init_180mhz();
    timer_init();

    return 0UL;
}
