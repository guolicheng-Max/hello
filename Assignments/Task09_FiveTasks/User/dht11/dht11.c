#include "dht11.h"

/*
 * DHT11 单总线时序:
 *   主机拉低 >=18ms -> 拉高 20~40us -> 读响应(低80us+高80us)
 *   -> 40 位数据: 每位 50us 低电平后, 26~28us 高=0, 70us 高=1
 * 72MHz 下用空循环粗略延时, _us 已按经验校准。
 */

static void DHT11_Delay_us(uint32_t us)
{
    /* 72MHz: 每次循环约 8 个周期, 72/8=9 次循环约 1us */
    while (us--)
    {
        volatile uint8_t n = 9;
        while (n--) {}
    }
}

/* 数据脚切换成输出 / 输入 */
static void DHT11_Mode_Out(void)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin   = DHT11_GPIO_PIN;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIO_PORT, &g);
}

static void DHT11_Mode_In(void)
{
    GPIO_InitTypeDef g;
    g.GPIO_Pin  = DHT11_GPIO_PIN;
    g.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(DHT11_GPIO_PORT, &g);
}

void DHT11_Init(void)
{
    RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);
    DHT11_Mode_In();
}

/* 读一个字节: 高位先出 */
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;

    for (i = 0; i < 8; i++)
    {
        /* 等 50us 低电平结束 */
        while (!(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN)) {}
        /* 再等约 30us 判断电平: 仍为高则是 1 */
        DHT11_Delay_us(30);
        byte <<= 1;
        if (DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN)
        {
            byte |= 1;
        }
        /* 等这一位的高电平结束 */
        while ((DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN)) {}
    }
    return byte;
}

uint8_t DHT11_Read(DHT11_Data *data)
{
    uint8_t buf[5], i, timeout;

    /* 1. 主机发开始信号: 拉低 18ms, 拉高 30us */
    DHT11_Mode_Out();
    DHT11_GPIO_PORT->BRR = DHT11_GPIO_PIN;   /* 拉低 */
    DHT11_Delay_us(18000);
    DHT11_GPIO_PORT->BSRR = DHT11_GPIO_PIN;  /* 拉高 */
    DHT11_Delay_us(30);

    /* 2. 转为输入, 等待 DHT11 的响应低电平 */
    DHT11_Mode_In();
    timeout = 100;
    while ((DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) && timeout--)
    {
        DHT11_Delay_us(10);
    }
    if (timeout == 0)
    {
        return 1;   /* 无响应 */
    }

    /* 等响应低(80us)结束 */
    timeout = 100;
    while (!(DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) && timeout--)
    {
        DHT11_Delay_us(10);
    }
    if (timeout == 0)
    {
        return 1;
    }
    /* 等响应高(80us)结束 */
    timeout = 100;
    while ((DHT11_GPIO_PORT->IDR & DHT11_GPIO_PIN) && timeout--)
    {
        DHT11_Delay_us(10);
    }
    if (timeout == 0)
    {
        return 1;
    }

    /* 3. 读 5 字节: 湿度整数/小数, 温度整数/小数, 校验和 */
    for (i = 0; i < 5; i++)
    {
        buf[i] = DHT11_ReadByte();
    }

    /* 4. 校验: 前四字节之和 = 第五字节 */
    if ((uint8_t)(buf[0] + buf[1] + buf[2] + buf[3]) != buf[4])
    {
        return 2;   /* 校验错 */
    }

    data->humidity_int = buf[0];
    data->humidity_dec = buf[1];
    data->temp_int     = buf[2];
    data->temp_dec     = buf[3];
    return 0;
}
