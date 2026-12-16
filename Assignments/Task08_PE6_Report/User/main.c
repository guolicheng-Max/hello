#include "stm32f10x.h"
#include "systick.h"
#include "usart.h"
#include "pe6.h"

/* 每 500ms 把 PE6 电平发到串口助手一次 */
static uint32_t s_pe6_tick = 0;

static void PE6_Report_Task(void)
{
    uint32_t now = SysTick_GetTick();

    if ((now - s_pe6_tick) >= 500)
    {
        s_pe6_tick = now;

        if (PE6_Read())
        {
            USART1_Puts("PE6=1\r\n");
        }
        else
        {
            USART1_Puts("PE6=0\r\n");
        }
    }
}

/**
  * @brief  Task08 主函数
  *         读 JP4 的 E6（=PE6）引脚电平，通过 USART1 发到串口助手
  *         串口 115200 8-N-1；PE6 上拉输入：悬空=1，接地=0
  */
int main(void)
{
    SysTick_Init();
    USART1_Init();
    PE6_Init();          /* 初始化 PE6 为上拉输入 */

    USART1_PrintBanner();

    while (1)
    {
        PE6_Report_Task();   /* 定时上报 PE6 电平 */
    }
}

/*********************************************END OF FILE**********************/
