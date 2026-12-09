#include "beep.h"

/**
  * @brief  Initialize PA8 as push-pull output for the buzzer.
  *         Active high: BEEP_ON() sounds, BEEP_OFF() silences.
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
