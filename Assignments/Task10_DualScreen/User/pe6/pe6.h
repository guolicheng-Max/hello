#ifndef __PE6_H
#define __PE6_H
#include "stm32f10x.h"

/* PE6 初始化：配置为上拉输入（悬空=1，接地=0） */
void PE6_Init(void);

/* 读 PE6 电平：返回 0 或 1 */
uint8_t PE6_Read(void);

#endif
