#include "tasks.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "stm32f10x_usart.h"

#include "rgbled.h"
#include "beep.h"
#include "key.h"
#include "usart.h"
#include "dht11.h"

/* ============ 共享资源 ============ */
QueueHandle_t g_sensor_queue;              /* DHT11 -> UART 的数据队列 */
volatile uint8_t g_led_run  = 1;           /* LED 任务运行开关, 上电默认开 */
volatile uint8_t g_beep_run = 1;           /* 蜂鸣器任务运行开关 */

/* 每个任务都给自己一个独立栈; 单位: 字(4字节) */
#define STK_CORE    128
#define STK_LED     128
#define STK_BEEP    128
#define STK_KEY     128
#define STK_UART    160
#define STK_DHT11   160

/* 优先级: 数字越大越高 */
#define PRIO_CORE   4
#define PRIO_KEY    3
#define PRIO_UART   2
#define PRIO_LED    2
#define PRIO_BEEP   1
#define PRIO_DHT11  1

/* RGB 轮播顺序: 红绿蓝黄青品红白 */
static const RGBLED_Color s_colors[] = {
    RGBLED_RED, RGBLED_GREEN, RGBLED_BLUE, RGBLED_YELLOW,
    RGBLED_CYAN, RGBLED_MAGENTA, RGBLED_WHITE
};
#define COLOR_COUNT (sizeof(s_colors) / sizeof(s_colors[0]))

/* =========================================================
 * 任务一: LED —— RGB 混色循环
 * 关键点: 用 vTaskDelay 让出 CPU, 不用 delay 死等。
 * ========================================================= */
void Task_LED(void *arg)
{
    uint8_t i = 0;

    (void)arg;
    while (1)
    {
        if (g_led_run)
        {
            RGBLED_On(s_colors[i]);       /* 亮当前颜色 */
            vTaskDelay(pdMS_TO_TICKS(500)); /* 让出 CPU 500ms */

            RGBLED_Off();                  /* 灭 */
            vTaskDelay(pdMS_TO_TICKS(300));

            i = (i + 1) % COLOR_COUNT;     /* 下一个颜色 */
        }
        else
        {
            RGBLED_Off();
            vTaskDelay(pdMS_TO_TICKS(50)); /* 关闭时也让出 CPU */
        }
    }
}

/* =========================================================
 * 任务二: BEEP —— 蜂鸣器 SOS 节奏
 * 点 150ms, 划 450ms, 同样用 vTaskDelay 让出 CPU。
 * ========================================================= */
void Task_BEEP(void *arg)
{
    (void)arg;
    while (1)
    {
        if (g_beep_run)
        {
            uint8_t k;
            /* ... --- ...  共 9 段 */
            for (k = 0; k < 9; k++)
            {
                BEEP_On();
                /* 第 3~5 段是划(450ms), 其余是点(150ms) */
                if (k >= 3 && k <= 5)
                {
                    vTaskDelay(pdMS_TO_TICKS(450));
                }
                else
                {
                    vTaskDelay(pdMS_TO_TICKS(150));
                }
                BEEP_Off();
                vTaskDelay(pdMS_TO_TICKS(150));  /* 段间间隔 */
            }
            vTaskDelay(pdMS_TO_TICKS(1000));      /* 一轮后停 1 秒 */
        }
        else
        {
            BEEP_Off();
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }
}

/* =========================================================
 * 任务三: KEY —— 每 10ms 扫描一次按键
 * K1: 开关 LED 任务;  K2: 开关蜂鸣器任务。
 * 扫描间隔 10ms 正好满足"每个任务不超过 10ms 就交出 CPU"。
 * ========================================================= */
void Task_KEY(void *arg)
{
    (void)arg;
    while (1)
    {
        KEY_Scan();                              /* 消抖扫描 */

        if (KEY_GetPress(KEY_K1))
        {
            g_led_run = !g_led_run;              /* K1 切换 LED */
        }
        if (KEY_GetPress(KEY_K2))
        {
            g_beep_run = !g_beep_run;            /* K2 切换蜂鸣器 */
        }

        vTaskDelay(pdMS_TO_TICKS(10));           /* 10ms 让出 CPU */
    }
}

/* =========================================================
 * 任务四: DHT11 —— 每 2 秒读一次温湿度
 * 读一次约 20ms(传感器时序要求), 之后立刻阻塞等待下一轮,
 * 不占用 CPU。
 * ========================================================= */
void Task_DHT11(void *arg)
{
    DHT11_Data d;

    (void)arg;
    while (1)
    {
        if (DHT11_Read(&d) == 0)
        {
            SensorMsg msg;
            msg.humidity    = d.humidity_int;
            msg.temperature = d.temp_int;
            /* 送给 UART 任务去显示, 队列等待 0ms: 满就丢弃, 绝不卡住 */
            xQueueSend(g_sensor_queue, &msg, 0);
        }
        vTaskDelay(pdMS_TO_TICKS(2000));         /* 2 秒读一次 */
    }
}

/* =========================================================
 * 任务五: UART —— 把温湿度发到串口助手
 * 平时阻塞在队列上(不占 CPU), 收到数据就打印一行。
 * ========================================================= */
void Task_UART(void *arg)
{
    SensorMsg msg;

    (void)arg;
    while (1)
    {
        if (xQueueReceive(g_sensor_queue, &msg, portMAX_DELAY) == pdTRUE)
        {
            char buf[48];
            /* 简单拼字符串: Temp=23C Hum=45% */
            const char *p = "Temp=";
            while (*p) { while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {} USART_SendData(USART1, *p++); }
            /* 温度十位/个位 */
            while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
            USART_SendData(USART1, '0' + msg.temperature / 10);
            while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
            USART_SendData(USART1, '0' + msg.temperature % 10);
            p = "C Hum=";
            while (*p) { while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {} USART_SendData(USART1, *p++); }
            while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
            USART_SendData(USART1, '0' + msg.humidity / 10);
            while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
            USART_SendData(USART1, '0' + msg.humidity % 10);
            p = "%\r\n";
            while (*p) { while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {} USART_SendData(USART1, *p++); }

            (void)buf;
        }
    }
}

/* =========================================================
 * 核心管理任务: 创建五个子任务, 然后自身低频运行。
 * 这就是图里的 "main task / 核心任务", 负责管理子任务。
 * ========================================================= */
void Task_Core(void *arg)
{
    (void)arg;

    /* 创建 DHT11 -> UART 的数据队列, 长度 4 */
    g_sensor_queue = xQueueCreate(4, sizeof(SensorMsg));

    /* 依次创建五个子任务 */
    xTaskCreate(Task_LED,    "LED",    STK_LED,    NULL, PRIO_LED,    NULL);
    xTaskCreate(Task_BEEP,   "BEEP",   STK_BEEP,   NULL, PRIO_BEEP,   NULL);
    xTaskCreate(Task_KEY,    "KEY",    STK_KEY,    NULL, PRIO_KEY,    NULL);
    xTaskCreate(Task_UART,   "UART",   STK_UART,   NULL, PRIO_UART,   NULL);
    xTaskCreate(Task_DHT11,  "DHT11",  STK_DHT11,  NULL, PRIO_DHT11,  NULL);

    /* 管理任务本身: 每 5 秒让出一次, 不干扰子任务 */
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

/* 对外唯一入口 */
void Tasks_Init(void)
{
    xTaskCreate(Task_Core, "Core", STK_CORE, NULL, PRIO_CORE, NULL);
}
