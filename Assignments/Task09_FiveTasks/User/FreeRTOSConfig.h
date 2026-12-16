#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* ---- 时钟与节拍 ---- */
#define configUSE_PREEMPTION                 1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE              0
#define configCPU_CLOCK_HZ                   ( 72000000UL )
#define configTICK_RATE_HZ                   ( 1000 )       /* 1ms 一个节拍 */

/* ---- 任务与内存 ---- */
#define configMAX_PRIORITIES                 ( 5 )
#define configMINIMAL_STACK_SIZE             ( 128 )        /* 单位:字 */
#define configMAX_TASK_NAME_LEN              ( 16 )
#define configUSE_16_BIT_TICKS               0
#define configIDLE_SHOULD_YIELD              1
#define configTOTAL_HEAP_SIZE                ( 15 * 1024 )  /* F103ZE 有 64K RAM */

/* ---- 内核功能开关 ---- */
#define configUSE_MUTEXES                    1
#define configUSE_RECURSIVE_MUTEXES          1
#define configUSE_COUNTING_SEMAPHORES        1
#define configUSE_QUEUE_SETS                 0
#define configUSE_TASK_NOTIFICATIONS         1
#define configUSE_TRACE_FACILITY             0
#define configUSE_STATS_FORMATTING_FUNCTIONS 0
#define configUSE_CO_ROUTINES                0
#define configMAX_CO_ROUTINE_PRIORITIES      ( 2 )
#define configSUPPORT_DYNAMIC_ALLOCATION     1
#define configSUPPORT_STATIC_ALLOCATION      0
#define configUSE_IDLE_HOOK                  0
#define configUSE_TICK_HOOK                  0

/* ---- 软件定时器 ---- */
#define configUSE_TIMERS                     1
#define configTIMER_TASK_PRIORITY            ( 3 )
#define configTIMER_QUEUE_LENGTH             10
#define configTIMER_TASK_STACK_DEPTH         ( 128 )

/* ---- 中断优先级 (Cortex-M3 用 4 位优先级) ---- */
#define configPRIO_BITS                      4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
#define configKERNEL_INTERRUPT_PRIORITY \
        ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
        ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* ---- 断言 ---- */
#define configASSERT( x ) if( ( x ) == 0 ) { taskDISABLE_INTERRUPTS(); for( ;; ); }

/* ---- 需要用到的 API ---- */
#define INCLUDE_vTaskSuspend                 1
#define INCLUDE_vTaskDelay                   1
#define INCLUDE_vTaskDelayUntil              1
#define INCLUDE_xTaskGetSchedulerState       1

/* ---- 把内核的 SVC / PendSV 映射到启动文件的中断向量名 ----
 * SysTick 不映射: 由 stm32f10x_it.c 里的 SysTick_Handler
 * 同时调用 SysTick_IncTick() 和 xPortSysTickHandler()
 */
#define vPortSVCHandler        SVC_Handler
#define xPortPendSVHandler     PendSV_Handler

#endif /* FREERTOS_CONFIG_H */
