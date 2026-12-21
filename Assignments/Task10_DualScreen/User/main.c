#include "stm32f10x.h"
#include "systick.h"
#include "usart.h"
#include "dht11.h"
#include "ili9341.h"
#include "FreeRTOS.h"
#include "task.h"
#include "tasks.h"

/**
  * @brief  Task10 主函数 —— 两个任务, 一块屏幕分上下两区
  *
  *   Task_Logo : 上半屏显示 logo (纯图形, 无中文)
  *   Task_Info : 下半屏显示 姓名/学号/班级 + 温湿度
  *
  *   核心任务 Task_Core 创建这两个显示任务, 由 FreeRTOS 调度。
  */
int main(void)
{
    /* 1. 硬件初始化 (调度器启动前, 一次性完成) */
    SysTick_Init();
    USART1_Init();
    DHT11_Init();
    LCD_Init();                 /* 初始化 ILI9341 (FSMC) */

    USART1_Puts("\r\n=== Task10 Dual-Screen Display ===\r\n");
    USART1_Puts("Task1: Logo (top, no Chinese)\r\n");
    USART1_Puts("Task2: Name/ID/Class + Temp/Humi (bottom)\r\n");

    /* 2. 创建核心任务, 由内核调度 */
    Tasks_Init();

    /* 3. 启动调度器, 从此永不返回 */
    vTaskStartScheduler();

    /* 调度器启动失败才会到这里 */
    while (1)
    {
    }
}
