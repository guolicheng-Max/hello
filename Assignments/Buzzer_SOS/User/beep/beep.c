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
  * @brief  Play one Morse character. '.' = dot (1 unit), '-' = dash (3 units).
  *         A 1-unit gap is inserted after every symbol.
  */
static void BEEP_MorseChar(const char *code)
{
    while (*code != '\0')
    {
        if (*code == '.')
        {
            BEEP_Beep(BEEP_DOT_ON_MS, BEEP_GAP_MS);
        }
        else if (*code == '-')
        {
            BEEP_Beep(BEEP_DASH_ON_MS, BEEP_GAP_MS);
        }
        code++;
    }
}

/**
  * @brief  SOS distress signal in Morse code: ... --- ...
  *         3 dots (S), 3 dashes (O), 3 dots (S), then a word gap.
  */
void BEEP_SOS(void)
{
    BEEP_MorseChar("...");
    BEEP_Delay_ms(BEEP_CHAR_GAP_MS - BEEP_GAP_MS);
    BEEP_MorseChar("---");
    BEEP_Delay_ms(BEEP_CHAR_GAP_MS - BEEP_GAP_MS);
    BEEP_MorseChar("...");
    BEEP_Delay_ms(BEEP_WORD_GAP_MS - BEEP_GAP_MS);
}
