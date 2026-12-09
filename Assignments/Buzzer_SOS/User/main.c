#include "stm32f10x.h"
#include "beep.h"

/**
  * @brief  主函数 - 作业1：蜂鸣器 SOS 求救信号
  * @param  无
  * @retval 无
  */
int main(void)
{
    BEEP_Init();

    while (1)
    {
        BEEP_SOS();
    }
}

/*********************************************END OF FILE**********************/
