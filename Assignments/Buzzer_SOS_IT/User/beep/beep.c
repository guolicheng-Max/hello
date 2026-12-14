#include "beep.h"

/*
 * Interrupt-driven buzzer (TIM2 update interrupt, 1 ms).
 * The SOS pattern is stored as a sequence of (level, duration) steps.
 * The ISR calls BEEP_Tick() every 1 ms; the main loop never blocks.
 */

/* One step: on = 1 -> buzzer ON (active high), on = 0 -> OFF; ms = duration */
typedef struct
{
    uint8_t  on;
    uint16_t ms;
} BEEP_Step;

/* SOS = ... --- ...  (dot 150ms, dash 450ms, symbol gap 150ms,
   char gap 450ms, word gap 1050ms).  Gaps are split so the sequence
   is a flat list of alternating ON/OFF segments. */
static const BEEP_Step s_sos[] =
{
    /* S: three dots */
    {1, BEEP_DOT_ON_MS},  {0, BEEP_GAP_MS},
    {1, BEEP_DOT_ON_MS},  {0, BEEP_GAP_MS},
    {1, BEEP_DOT_ON_MS},  {0, BEEP_CHAR_GAP_MS},
    /* O: three dashes */
    {1, BEEP_DASH_ON_MS}, {0, BEEP_GAP_MS},
    {1, BEEP_DASH_ON_MS}, {0, BEEP_GAP_MS},
    {1, BEEP_DASH_ON_MS}, {0, BEEP_CHAR_GAP_MS},
    /* S: three dots */
    {1, BEEP_DOT_ON_MS},  {0, BEEP_GAP_MS},
    {1, BEEP_DOT_ON_MS},  {0, BEEP_GAP_MS},
    {1, BEEP_DOT_ON_MS},  {0, BEEP_WORD_GAP_MS}
};
#define SOS_STEP_COUNT  (sizeof(s_sos) / sizeof(s_sos[0]))

static uint16_t s_step = 0;    /* current step index */
static uint16_t s_tick = 0;    /* milliseconds elapsed in current step */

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

    TIM_TimeBaseStructure.TIM_Period        = 10 - 1;       /* ARR */
    TIM_TimeBaseStructure.TIM_Prescaler     = 7200 - 1;     /* PSC */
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
  * @brief  Initialize PA8 and start the interrupt-driven SOS.
  */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);
    GPIO_InitStructure.GPIO_Pin   = BEEP_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    s_step = 0;
    s_tick = 0;
    if (s_sos[0].on) BEEP_ON(); else BEEP_OFF();

    TIM2_Init_1ms();
}

/**
  * @brief  Called from TIM2_IRQHandler every 1 ms.
  *         Advance the SOS state machine; no delay, no blocking.
  */
void BEEP_Tick(void)
{
    s_tick++;
    if (s_tick >= s_sos[s_step].ms)
    {
        s_tick = 0;
        s_step++;
        if (s_step >= SOS_STEP_COUNT)
        {
            s_step = 0;
        }
        if (s_sos[s_step].on) BEEP_ON(); else BEEP_OFF();
    }
}
