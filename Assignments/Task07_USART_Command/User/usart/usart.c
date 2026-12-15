#include "usart.h"

/*
 * Task07: USART1 RXNE interrupt echo + command control.
 * - PA9 = TX (alternate push-pull), PA10 = RX (floating input)
 * - 115200 baud, 8 data bits, no parity, 1 stop bit
 * - 收到 1/2/3/4 时在 main.c 里控制 LED 和蜂鸣器，并回显收到的字符
 */

/* Send one string: wait for TXE before writing each byte */
void USART1_Puts(const char *str)
{
    while (*str != '\0')
    {
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
        USART_SendData(USART1, (uint16_t)*str++);
    }
}

/* 上电提示：打开串口调试助手就能看到命令说明 */
void USART1_PrintBanner(void)
{
    USART1_Puts("\r\n=== Task07 USART1 command control ===\r\n");
    USART1_Puts("Baud 115200 8-N-1\r\n");
    USART1_Puts("Send 1: LED on (SysTick color show)\r\n");
    USART1_Puts("Send 2: LED off\r\n");
    USART1_Puts("Send 3: BEEP on\r\n");
    USART1_Puts("Send 4: BEEP off\r\n");
}

/* USART1 init: GPIO + 115200 8-N-1 + RXNE interrupt */
void USART1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* Clock: USART1 and GPIOA both on APB2 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    /* PA9  = USART1_TX, alternate function push-pull */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* PA10 = USART1_RX, floating input */
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 115200 8-N-1, no hardware flow control, TX + RX */
    USART_InitStructure.USART_BaudRate            = USART1_BAUDRATE;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);

    /* Enable RXNE interrupt: fires each time a byte arrives */
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel                   = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
}

/* 收到一个字节：先交给 main.c 处理命令，再原样回显 */
void USART1_RXNE_Handler(void)
{
    uint16_t ch;

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        ch = USART_ReceiveData(USART1);   /* 读 DR 会自动清 RXNE 标志 */

        USART1_Command_Handler((uint8_t)ch);   /* 1/2/3/4 控制命令 */

        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET) {}
        USART_SendData(USART1, ch);       /* 回显，方便调试助手看结果 */
    }
}
