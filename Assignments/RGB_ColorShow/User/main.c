#include "stm32f10x.h"
#include "rgbled.h"

/**
  * @brief  主函数 - 作业2：RGB 三原色混色演示
  *         单色(红绿蓝) -> 两两组合(黄青品红) -> 三色同亮(白光)
  * @param  无
  * @retval 无
  */
int main(void)
{
    RGBLED_Init();

    while (1)
    {
        RGBLED_ColorShow();
    }
}

/*********************************************END OF FILE**********************/
