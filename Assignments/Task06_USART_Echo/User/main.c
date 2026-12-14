#include "stm32f10x.h"
#include "systick.h"
#include "key.h"
#include "beep.h"
#include "rgbled.h"
#include "usart.h"

/* Color sequence: same order as the previous color-show assignment */
static const RGBLED_Color s_colors[] = {
    RGBLED_RED, RGBLED_GREEN, RGBLED_BLUE,
    RGBLED_YELLOW, RGBLED_CYAN, RGBLED_MAGENTA,
    RGBLED_WHITE
};
#define COLOR_COUNT  (sizeof(s_colors) / sizeof(s_colors[0]))

static uint8_t  s_led_show_on = 0;   /* K1 toggle: 1 = show running */
static uint8_t  s_color_idx   = 0;
static uint8_t  s_color_phase = 0;   /* 0 = light on, 1 = light off */
static uint32_t s_color_tick  = 0;

static uint8_t  s_beep_on = 0;       /* K2 toggle: 1 = buzzer sounding */

/**
  * @brief  Non-blocking RGB color-show state machine.
  *         Cycles red -> green -> blue -> yellow -> cyan -> magenta -> white,
  *         each ON for 500 ms and OFF for 300 ms, repeating while enabled.
  */
static void ColorShow_Task(void)
{
    uint32_t now;

    if (!s_led_show_on)
    {
        return;
    }

    now = SysTick_GetTick();

    if (s_color_phase == 0)
    {
        if ((now - s_color_tick) >= RGBLED_SHOW_ON_MS)
        {
            RGBLED_Off();
            s_color_phase = 1;
            s_color_tick = now;
        }
    }
    else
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
  * @brief  主函数 - Task06：USART1 接收中断回显 + 按键控制
  *         串口: 115200 8-N-1，打一个字符回显一个
  *         K1 (PA0): 按一下开启 RGB 混色循环，再按一下熄灭
  *         K2 (PC13): 按一下蜂鸣器长鸣，再按一下停止
  */
int main(void)
{
    SysTick_Init();
    USART1_Init();
    BEEP_Init();
    RGBLED_Init();
    KEY_Init();

    USART1_PrintBanner();   /* 上电在调试助手里打印标题 */

    while (1)
    {
        KEY_Scan();

        /* K1: toggle RGB color show */
        if (KEY_GetPress(KEY_K1))
        {
            s_led_show_on = (uint8_t)(!s_led_show_on);
            if (s_led_show_on)
            {
                s_color_idx = 0;
                s_color_phase = 0;
                s_color_tick = SysTick_GetTick();
                RGBLED_On(s_colors[0]);
            }
            else
            {
                RGBLED_Off();
            }
        }

        /* K2: toggle buzzer (continuous long beep) */
        if (KEY_GetPress(KEY_K2))
        {
            s_beep_on = (uint8_t)(!s_beep_on);
            if (s_beep_on)
            {
                BEEP_On();
            }
            else
            {
                BEEP_Off();
            }
        }

        ColorShow_Task();
    }
}

/*********************************************END OF FILE**********************/
