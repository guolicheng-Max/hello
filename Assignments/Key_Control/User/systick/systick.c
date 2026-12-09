#include "systick.h"

static volatile uint32_t s_uwTick = 0;

/**
  * @brief  Configure SysTick to generate one interrupt every 1 ms.
  *         The interrupt handler calls SysTick_IncTick().
  */
void SysTick_Init(void)
{
    /* 72000000 / 1000 = 72000 ticks = 1 ms */
    SysTick_Config(SystemCoreClock / 1000UL);
}

uint32_t SysTick_GetTick(void)
{
    return s_uwTick;
}

void SysTick_IncTick(void)
{
    s_uwTick++;
}
