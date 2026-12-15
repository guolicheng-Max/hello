#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"

/* USART1: TX = PA9, RX = PA10, 115200 8-N-1 */
#define USART1_BAUDRATE   115200

/* Print one NUL-terminated string over USART1 */
void USART1_Puts(const char *str);

/* Print banner once after power-on */
void USART1_PrintBanner(void);

/* Initialize GPIO + USART1 + RXNE interrupt */
void USART1_Init(void);

/* RXNE interrupt body, called from USART1_IRQHandler in stm32f10x_it.c */
void USART1_RXNE_Handler(void);

/* 收到 1/2/3/4 后执行具体动作，由 main.c 实现 */
void USART1_Command_Handler(uint8_t ch);

#endif /* __USART_H */
