#include "pe6.h"

/*
 * JP4 上的 E6 引脚 = 芯片 PE6
 * 用上拉输入：引脚悬空时读到 1，接地时读到 0
 */
void PE6_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 使能 GPIOE 时钟（E 口挂在 APB2） */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   /* 上拉输入 */
    GPIO_Init(GPIOE, &GPIO_InitStructure);
}

/* 读 PE6 的高低电平 */
uint8_t PE6_Read(void)
{
    return GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_6);
}
