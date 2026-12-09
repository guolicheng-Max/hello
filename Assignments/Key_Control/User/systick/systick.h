#ifndef __SYSTICK_H
#define __SYSTICK_H

#include "stm32f10x.h"

/* 1 ms time base for non-blocking timing (button debounce, color show) */
void SysTick_Init(void);
uint32_t SysTick_GetTick(void);
void SysTick_IncTick(void);   /* called from SysTick_Handler in stm32f10x_it.c */

#endif /* __SYSTICK_H */
