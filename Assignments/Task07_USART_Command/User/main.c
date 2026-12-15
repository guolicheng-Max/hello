#include "stm32f10x.h"
#include "systick.h"
#include "beep.h"
#include "rgbled.h"
#include "usart.h"

/* 颜色顺序：沿用上一次 RGB 混色作业 */
static const RGBLED_Color s_colors[] = {
    RGBLED_RED, RGBLED_GREEN, RGBLED_BLUE,
    RGBLED_YELLOW, RGBLED_CYAN, RGBLED_MAGENTA,
    RGBLED_WHITE
};
#define COLOR_COUNT  (sizeof(s_colors) / sizeof(s_colors[0]))

/* LED 状态：1=亮灯循环，0=熄灭 */
static uint8_t  s_led_show_on = 0;
static uint8_t  s_color_idx   = 0;
static uint8_t  s_color_phase = 0;   /* 0=亮，1=灭 */
static uint32_t s_color_tick  = 0;

/* 蜂鸣器状态：1=响，0=不响 */
static uint8_t  s_beep_on = 0;

/**
  * @brief  LED 混色任务（用 SysTick 计时，不用 delay 死等）
  *         红→绿→蓝→黄→青→品红→白，亮 500ms、灭 300ms，循环
  */
static void ColorShow_Task(void)
{
    uint32_t now;

    if (!s_led_show_on)
    {
        return;
    }

    now = SysTick_GetTick();

    if (s_color_phase == 0)          /* 当前正在亮 */
    {
        if ((now - s_color_tick) >= RGBLED_SHOW_ON_MS)
        {
            RGBLED_Off();
            s_color_phase = 1;
            s_color_tick = now;
        }
    }
    else                             /* 当前正在灭 */
    {
        if ((now - s_color_tick) >= RGBLED_SHOW_OFF_MS)
        {
            s_color_idx++;
            if (s_color_idx >= COLOR_COUNT)
            {
                s_color_idx = 0;
            }
            RGBLED_On(s_colors[s_color_idx]);
            s_color_phase = 0;
            s_color_tick = now;
        }
    }
}

/**
  * @brief  串口收到字符后执行动作（由 usart.c 的 RXNE 中断调用）
  *         1 = LED 开始混色循环
  *         2 = LED 熄灭
  *         3 = 蜂鸣器响
  *         4 = 蜂鸣器停
  */
void USART1_Command_Handler(uint8_t ch)
{
    switch (ch)
    {
        case '1':
            s_led_show_on = 1;
            s_color_idx = 0;
            s_color_phase = 0;
            s_color_tick = SysTick_GetTick();
            RGBLED_On(s_colors[0]);
            break;

        case '2':
            s_led_show_on = 0;
            RGBLED_Off();
            break;

        case '3':
            s_beep_on = 1;
            BEEP_On();
            break;

        case '4':
            s_beep_on = 0;
            BEEP_Off();
            break;

        default:
            break;
    }
}

/**
  * @brief  Task07 主函数
  *         串口 115200 8-N-1：发 1/2/3/4 控制 LED 和蜂鸣器
  *         LED 用 SysTick 非阻塞定时；按键模块本次不再使用
  */
int main(void)
{
    SysTick_Init();
    USART1_Init();
    BEEP_Init();
    RGBLED_Init();

    USART1_PrintBanner();

    while (1)
    {
        ColorShow_Task();   /* SysTick 负责 LED 亮灭节奏 */
    }
}

/*********************************************END OF FILE**********************/
