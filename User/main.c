#include "stm32f10x.h"
#include "beep.h"
#include "rgbled.h"

/**
  * @brief  主函数
  * @param  无
  * @retval 无
  */
int main(void)
{
    BEEP_Init();
    RGBLED_Init();

    while (1)
    {
        RGBLED_ColorShow();   /* 三原色混色演示 */
        BEEP_SOS();           /* SOS 求救信号 */
    }
}

/*********************************************END OF FILE**********************/
