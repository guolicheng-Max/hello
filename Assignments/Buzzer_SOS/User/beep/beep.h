#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"

/* PA8 -> R19(1K) -> NPN Q4 base, emitter to GND, active high */
#define BEEP_GPIO_PORT        GPIOA
#define BEEP_GPIO_PIN         GPIO_Pin_8
#define BEEP_GPIO_CLK         RCC_APB2Periph_GPIOA

#define BEEP_ON()             GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_OFF()            GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)

/* Morse code timing: 1 unit = 150 ms
   dot = 1 unit, dash = 3 units,
   symbol gap = 1 unit, character gap = 3 units, word gap = 7 units */
#define BEEP_UNIT_MS          150
#define BEEP_DOT_ON_MS        (BEEP_UNIT_MS)
#define BEEP_DASH_ON_MS       (3 * BEEP_UNIT_MS)
#define BEEP_GAP_MS           (BEEP_UNIT_MS)
#define BEEP_CHAR_GAP_MS      (3 * BEEP_UNIT_MS)
#define BEEP_WORD_GAP_MS      (7 * BEEP_UNIT_MS)

void BEEP_Init(void);
void BEEP_On(void);
void BEEP_Off(void);
void BEEP_Delay_ms(uint32_t ms);
void BEEP_Beep(uint32_t on_ms, uint32_t off_ms);
void BEEP_SOS(void);

#endif /* __BEEP_H */
