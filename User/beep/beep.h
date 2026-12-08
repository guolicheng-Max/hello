#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"

/* PA8 -> R19(1K) -> NPN Q4 base, emitter to GND, active high */
#define BEEP_GPIO_PORT        GPIOA
#define BEEP_GPIO_PIN         GPIO_Pin_8
#define BEEP_GPIO_CLK         RCC_APB2Periph_GPIOA

#define BEEP_ON()             GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()            GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)

/* Timing of the "two short, one long" pattern, in milliseconds */
#define BEEP_SHORT_ON_MS      150
#define BEEP_SHORT_OFF_MS     150
#define BEEP_LONG_ON_MS       600
#define BEEP_LONG_OFF_MS      800
#define BEEP_CYCLE_GAP_MS     1200

void BEEP_Init(void);
void BEEP_On(void);
void BEEP_Off(void);
void BEEP_Delay_ms(uint32_t ms);
void BEEP_Beep(uint32_t on_ms, uint32_t off_ms);
void BEEP_TwoShortOneLong(void);

#endif /* __BEEP_H */
