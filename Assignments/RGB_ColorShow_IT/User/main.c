#include "stm32f10x.h"
#include "rgbled.h"

/**
  * @brief  主函数 - 作业2（中断版）：RGB 三原色混色演示
  *         红绿蓝 -> 黄青品红 -> 白，节奏由 TIM2 每 1ms 中断驱动。
  */
int main(void)
{
    RGBLED_Init();

    while (1)
    {
        /* 所有时序交给 TIM2 中断处理，主循环空转 */
    }
}

/*********************************************END OF FILE**********************/
