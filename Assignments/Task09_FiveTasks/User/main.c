#include "stm32f10x.h"
#include "systick.h"
#include "usart.h"
#include "rgbled.h"
#include "beep.h"
#include "key.h"
#include "dht11.h"
#include "FreeRTOS.h"
#include "task.h"
#include "tasks.h"

/**
  * @brief  Task09 主函数 —— FreeRTOS 管理五个子任务
  *
  *   核心任务(Task_Core) 负责创建并管理五个子任务:
  *     LED   : RGB 混色循环 (vTaskDelay 让出 CPU)
  *     BEEP  : 蜂鸣器 SOS 节奏
  *     KEY   : 每 10ms 扫描 K1/K2, 控制 LED/蜂鸣器开关
  *     DHT11 : 每 2 秒读温湿度, 通过队列送 UART
  *     UART  : 把温湿度发到串口助手 (115200 8-N-1)
  *
  *   每个任务最多 10ms 内就会 vTaskDelay 交出 CPU, 互不耽误。
  */
int main(void)
{
    /* 1. 硬件初始化 (调度器启动前, 一次性完成) */
    SysTick_Init();
    USART1_Init();
    RGBLED_Init();
    BEEP_Init();
    KEY_Init();
    DHT11_Init();

    USART1_Puts("\r\n=== Task09 FreeRTOS five tasks ===\r\n");
    USART1_Puts("Core manages: LED / BEEP / KEY / UART / DHT11\r\n");
    USART1_Puts("K1 toggles RGB, K2 toggles BEEP. Temp reported every 2s.\r\n");

    /* 2. 创建核心任务, 它由内核调度 */
    Tasks_Init();

    /* 3. 启动调度器, 从此永不返回 */
    vTaskStartScheduler();

    /* 调度器启动失败才会到这里 */
    while (1)
    {
    }
}
