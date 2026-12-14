#include "rgbled.h"

/*
 * Interrupt-driven RGB color show (TIM2 update interrupt, 1 ms).
 * Sequence: primaries (red/green/blue) -> pairs (yellow/cyan/magenta)
 *           -> white, each ON 500 ms / OFF 300 ms, 600 ms gap per round.
 * The ISR calls RGBLED_Tick() every 1 ms; the main loop never blocks.
 */

static const RGBLED_Color s_colors[] =
{
    RGBLED_RED, RGBLED_GREEN, RGBLED_BLUE,
    RGBLED_YELLOW, RGBLED_CYAN, RGBLED_MAGENTA,
    RGBLED_WHITE
};
#define COLOR_COUNT  (sizeof(s_colors) / sizeof(s_colors[0]))

/* phase 0 = color ON, 1 = OFF gap, 2 = end-of-round gap */
static uint8_t  s_phase = 0;
static uint8_t  s_index = 0;
static uint16_t s_tick  = 0;

/**
  * @brief  Configure TIM2 to generate an update interrupt every 1 ms.
  *         SystemCoreClock = 72 MHz, PSC = 7200-1 -> 10 kHz,
  *         ARR = 10-1 -> 1 kHz (1 ms).
  */
static void TIM2_Init_1ms(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_TimeBaseStructure.TIM_Period        = 10 - 1;
    TIM_TimeBaseStructure.TIM_Prescaler     = 7200 - 1;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode   = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    TIM_Cmd(TIM2, ENABLE);
}

/**
  * @brief  Initialize PB5/PB0/PB1 as push-pull outputs (common anode:
  *         LOW lights a channel), then start the interrupt-driven show.
  */
void RGBLED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = RGBLED_ALL_PINS;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    s_phase = 0;
    s_index = 0;
    s_tick  = 0;
    RGBLED_On(s_colors[0]);

    TIM2_Init_1ms();
}

/**
  * @brief  Turn the RGB LED off (all channels HIGH for common anode).
  */
void RGBLED_Off(void)
{
    GPIO_SetBits(GPIOB, RGBLED_ALL_PINS);
}

/**
  * @brief  Light the requested color: active channels LOW, others HIGH.
  */
void RGBLED_On(RGBLED_Color color)
{
    uint16_t on_pins = 0;

    switch (color)
    {
        case RGBLED_RED:     on_pins = RGBLED_R_PIN; break;
        case RGBLED_GREEN:   on_pins = RGBLED_G_PIN; break;
        case RGBLED_BLUE:    on_pins = RGBLED_B_PIN; break;
        case RGBLED_YELLOW:  on_pins = RGBLED_R_PIN | RGBLED_G_PIN; break;
        case RGBLED_CYAN:    on_pins = RGBLED_G_PIN | RGBLED_B_PIN; break;
        case RGBLED_MAGENTA: on_pins = RGBLED_R_PIN | RGBLED_B_PIN; break;
        case RGBLED_WHITE:   on_pins = RGBLED_ALL_PINS; break;
        case RGBLED_OFF:
        default:             on_pins = 0; break;
    }

    GPIO_SetBits(GPIOB, RGBLED_ALL_PINS);
    GPIO_ResetBits(GPIOB, on_pins);
}

/**
  * @brief  Called from TIM2_IRQHandler every 1 ms.
  *         Advance the color-show state machine; no delay, no blocking.
  */
void RGBLED_Tick(void)
{
    s_tick++;
    if (s_phase == 0)
    {
        if (s_tick >= RGBLED_SHOW_ON_MS)
        {
            RGBLED_Off();
            s_phase = 1;
            s_tick  = 0;
        }
    }
    else if (s_phase == 1)
    {
        if (s_tick >= RGBLED_SHOW_OFF_MS)
        {
            s_index++;
            if (s_index >= COLOR_COUNT)
            {
                s_index = 0;
                s_phase = 2;          /* end of round: extra gap */
            }
            else
            {
                s_phase = 0;
            }
            s_tick = 0;
            RGBLED_On(s_colors[s_index]);
        }
    }
    else  /* phase 2: end-of-round gap, then restart from first color */
    {
        if (s_tick >= RGBLED_SHOW_GAP_MS)
        {
            s_phase = 0;
            s_index = 0;
            s_tick  = 0;
            RGBLED_On(s_colors[0]);
        }
    }
}
