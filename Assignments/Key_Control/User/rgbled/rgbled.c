#include "rgbled.h"

/**
  * @brief  Initialize PB5/PB0/PB1 as push-pull outputs for the RGB LED.
  *         Common anode -> output HIGH turns a channel OFF.
  */
void RGBLED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = RGBLED_ALL_PINS;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    RGBLED_Off();
}

/**
  * @brief  Turn the RGB LED off (all channels HIGH for common anode).
  */
void RGBLED_Off(void)
{
    GPIO_SetBits(GPIOB, RGBLED_ALL_PINS);
}

/**
  * @brief  Light the LED with the requested color.
  *         Each channel is LOW when active, HIGH otherwise.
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
