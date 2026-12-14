#include "stm32f10x.h"
#include "beep.h"

/**
  * @brief  主函数 - 作业1（中断版）：蜂鸣器 SOS 求救信号
  *         节奏由 TIM2 每 1ms 中断驱动，主循环不阻塞。
  */
int main(void)
{
    BEEP_Init();

    while (1)
    {
        /* 所有时序交给 TIM2 中断处理，主循环空转 */
    }
}

/*********************************************END OF FILE**********************/
