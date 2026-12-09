#include "key.h"
#include "systick.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
    uint8_t idle_level;    /* level when not pressed, detected at init */
    uint8_t last_level;    /* debounced level */
    uint8_t raw_level;     /* last raw sample */
    uint32_t change_tick;  /* tick when raw sample last changed */
    uint8_t press_event;   /* one-shot flag for a new press */
} KEY_State;

static KEY_State s_key1;
static KEY_State s_key2;

/**
  * @brief  Initialize one key as floating input and detect its idle level.
  *         The board has external pull resistors, so the idle level is
  *         sampled automatically -> no need to hard-code active polarity.
  */
static void KEY_InitOne(KEY_State *key, GPIO_TypeDef *port, uint16_t pin, uint32_t clk)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    uint32_t start;

    RCC_APB2PeriphClockCmd(clk, ENABLE);

    GPIO_InitStructure.GPIO_Pin = pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(port, &GPIO_InitStructure);

    key->port = port;
    key->pin = pin;

    /* wait a few ms for the input to settle, then sample idle level */
    start = SysTick_GetTick();
    while ((SysTick_GetTick() - start) < 5UL)
    {
    }
    key->idle_level = GPIO_ReadInputDataBit(port, pin);
    key->last_level = key->idle_level;
    key->raw_level = key->idle_level;
    key->change_tick = SysTick_GetTick();
    key->press_event = 0;
}

void KEY_Init(void)
{
    KEY_InitOne(&s_key1, KEY1_GPIO_PORT, KEY1_GPIO_PIN, KEY1_GPIO_CLK);
    KEY_InitOne(&s_key2, KEY2_GPIO_PORT, KEY2_GPIO_PIN, KEY2_GPIO_CLK);
}

/**
  * @brief  Debounce one key. A "press" is a level change that stays stable
  *         for KEY_DEBOUNCE_MS; each new press sets a one-shot event flag.
  */
static void KEY_Proc(KEY_State *key)
{
    uint8_t raw = GPIO_ReadInputDataBit(key->port, key->pin);
    uint32_t now = SysTick_GetTick();

    if (raw != key->raw_level)
    {
        key->raw_level = raw;
        key->change_tick = now;
    }

    if ((now - key->change_tick) >= KEY_DEBOUNCE_MS)
    {
        if (raw != key->last_level)
        {
            key->last_level = raw;
            /* changed away from idle level -> a press occurred */
            if (raw != key->idle_level)
            {
                key->press_event = 1;
            }
        }
    }
}

void KEY_Scan(void)
{
    KEY_Proc(&s_key1);
    KEY_Proc(&s_key2);
}

uint8_t KEY_GetPress(KEY_Id key)
{
    KEY_State *state;
    uint8_t event;

    if (key == KEY_K1)
    {
        state = &s_key1;
    }
    else
    {
        state = &s_key2;
    }

    event = state->press_event;
    state->press_event = 0;
    return event;
}
