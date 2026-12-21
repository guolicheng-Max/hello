#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f10x.h"

/* DHT11 数据脚 —— 如果要改接线, 只改下面两行即可 */
#define DHT11_GPIO_PORT   GPIOA
#define DHT11_GPIO_PIN    GPIO_Pin_1
#define DHT11_GPIO_CLK    RCC_APB2Periph_GPIOA

/* 读到的一包数据 */
typedef struct
{
    uint8_t humidity_int;    /* 湿度整数部分, 如 45 表示 45% */
    uint8_t humidity_dec;    /* 湿度小数部分 */
    uint8_t temp_int;        /* 温度整数部分, 如 23 表示 23℃ */
    uint8_t temp_dec;        /* 温度小数部分 */
} DHT11_Data;

void DHT11_Init(void);
uint8_t DHT11_Read(DHT11_Data *data);   /* 返回 0=成功, 1=无响应, 2=校验错 */

#endif /* __DHT11_H */
