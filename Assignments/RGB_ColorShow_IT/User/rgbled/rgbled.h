#ifndef __RGBLED_H
#define __RGBLED_H

#include "stm32f10x.h"

/* Onboard common-anode RGB LED (fire Guides开发板):
   R -> PB5 (TIM3_CH2), G -> PB0 (TIM3_CH3), B -> PB1 (TIM3_CH4)
   Common anode tied to 3V3, so IO LOW lights the channel. */
#define RGBLED_R_PORT         GPIOB
#define RGBLED_R_PIN          GPIO_Pin_5
#define RGBLED_G_PORT         GPIOB
#define RGBLED_G_PIN          GPIO_Pin_0
#define RGBLED_B_PORT         GPIOB
#define RGBLED_B_PIN          GPIO_Pin_1

#define RGBLED_ALL_PINS       (RGBLED_R_PIN | RGBLED_G_PIN | RGBLED_B_PIN)

/* Color-show timing */
#define RGBLED_SHOW_ON_MS     500
#define RGBLED_SHOW_OFF_MS    300
#define RGBLED_SHOW_GAP_MS    600

typedef enum
{
    RGBLED_OFF = 0,
    RGBLED_RED,
    RGBLED_GREEN,
    RGBLED_BLUE,
    RGBLED_YELLOW,
    RGBLED_CYAN,
    RGBLED_MAGENTA,
    RGBLED_WHITE
} RGBLED_Color;

void RGBLED_Init(void);   /* GPIO + TIM2 1ms interrupt, starts color show */
void RGBLED_On(RGBLED_Color color);
void RGBLED_Off(void);
void RGBLED_Tick(void);   /* called from TIM2_IRQHandler once per ms */

#endif /* __RGBLED_H */
