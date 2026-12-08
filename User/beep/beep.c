#include "beep.h"

/**
  * @brief  Initialize PA8 as push-pull output for the buzzer.
  */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BEEP_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    BEEP_OFF();
}

void BEEP_On(void)
{
    BEEP_ON();
}

void BEEP_Off(void)
{
    BEEP_OFF();
}

/**
  * @brief  Millisecond delay using SysTick polling, no interrupt required.
  */
void BEEP_Delay_ms(uint32_t ms)
{
    uint32_t ticks_per_ms;

    ticks_per_ms = SystemCoreClock / 1000UL;
    if (ticks_per_ms == 0UL)
    {
        ticks_per_ms = 1UL;
    }

    SysTick->LOAD = ticks_per_ms - 1UL;
    SysTick->VAL = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (ms > 0UL)
    {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0UL)
        {
        }
        ms--;
    }

    SysTick->CTRL = 0UL;
    SysTick->VAL = 0UL;
}

/**
  * @brief  Generate one beep: on for on_ms, then off for off_ms.
  */
void BEEP_Beep(uint32_t on_ms, uint32_t off_ms)
{
    BEEP_ON();
    BEEP_Delay_ms(on_ms);
    BEEP_OFF();
    BEEP_Delay_ms(off_ms);
}

/**
  * @brief  Pattern: short, short, long, then a longer pause.
  */
void BEEP_TwoShortOneLong(void)
{
    BEEP_Beep(BEEP_SHORT_ON_MS, BEEP_SHORT_OFF_MS);
    BEEP_Beep(BEEP_SHORT_ON_MS, BEEP_SHORT_OFF_MS);
    BEEP_Beep(BEEP_LONG_ON_MS, BEEP_LONG_OFF_MS);
    BEEP_Delay_ms(BEEP_CYCLE_GAP_MS);
}
