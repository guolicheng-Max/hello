#ifndef __TASKS_H
#define __TASKS_H

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* DHT11 读到的数据通过队列传给 UART 任务上报 */
typedef struct
{
    uint8_t humidity;
    uint8_t temperature;
} SensorMsg;

extern QueueHandle_t g_sensor_queue;

/* 全局开关: 由 KEY 任务设置, LED/BEEP 任务读取 */
extern volatile uint8_t g_led_run;
extern volatile uint8_t g_beep_run;

/* 创建全部任务 (由 main 调用一次) */
void Tasks_Init(void);

/* 五个子任务入口 */
void Task_LED(void *arg);
void Task_BEEP(void *arg);
void Task_KEY(void *arg);
void Task_UART(void *arg);
void Task_DHT11(void *arg);

/* 核心管理任务: 创建五个子任务 */
void Task_Core(void *arg);

#endif /* __TASKS_H */
