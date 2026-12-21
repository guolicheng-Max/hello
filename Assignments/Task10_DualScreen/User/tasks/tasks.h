#ifndef __TASKS_H
#define __TASKS_H

#include "stm32f10x.h"
#include "FreeRTOS.h"
#include "task.h"

/*
 * Task10 双屏显示作业
 * 两个任务, 一块 ILI9341 屏分上下两区:
 *   Task_Logo : 上半屏显示 logo (纯图形, 无中文)
 *   Task_Info : 下半屏显示 姓名/学号/班级 + 温湿度
 * 核心任务 Task_Core 负责初始化屏幕并创建这两个任务。
 */

void Tasks_Init(void);
void Task_Core(void *arg);
void Task_Logo(void *arg);
void Task_Info(void *arg);

#endif
