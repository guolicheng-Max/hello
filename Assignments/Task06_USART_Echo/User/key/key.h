#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

/* 野火指南者: K1 = PA0 (WKUP, 按下接3V3), K2 = PC13 (按下接GND) */
#define KEY1_GPIO_PORT        GPIOA
#define KEY1_GPIO_PIN         GPIO_Pin_0
#define KEY1_GPIO_CLK         RCC_APB2Periph_GPIOA
#define KEY2_GPIO_PORT        GPIOC
#define KEY2_GPIO_PIN         GPIO_Pin_13
#define KEY2_GPIO_CLK         RCC_APB2Periph_GPIOC

#define KEY_DEBOUNCE_MS       20

typedef enum
{
    KEY_K1 = 1,
    KEY_K2 = 2
} KEY_Id;

void KEY_Init(void);
void KEY_Scan(void);              /* call once per main-loop iteration */
uint8_t KEY_GetPress(KEY_Id key); /* returns 1 once per new press, then clears */

#endif /* __KEY_H */
