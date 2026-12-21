#include "ili9341.h"

/* 调度器启动前的简单延时 (72MHz 下经验值, 仅初始化阶段用) */
static void LCD_Delay_ms(uint32_t ms)
{
    uint32_t i;
    while (ms--)
    {
        for (i = 0; i < 7200; i++) { __NOP(); }
    }
}

/*
 * ILI9341 显示屏驱动 (标准库版本)
 * 关键: FSMC Bank1 NOR/SRAM, 16位数据, A16 作 RS, NE1 作片选
 * 命令地址 0x60000000, 数据地址 0x60020000
 * 初始化序列来自开源 ILI9341 驱动, 时序参数 AddressSetup=15/DataSetup=255
 */

/* ---------- 复位/背光 GPIO ---------- */
#define LCD_RST_PORT   GPIOE
#define LCD_RST_PIN    GPIO_Pin_1      /* PE1 = LCD_RST */
#define LCD_BL_PORT    GPIOD
#define LCD_BL_PIN     GPIO_Pin_12     /* PD12 = LCD_BL */

#define LCD_RST_LOW()  GPIO_ResetBits(LCD_RST_PORT, LCD_RST_PIN)
#define LCD_RST_HIGH() GPIO_SetBits(LCD_RST_PORT, LCD_RST_PIN)
#define LCD_BL_ON()    GPIO_SetBits(LCD_BL_PORT, LCD_BL_PIN)
#define LCD_BL_OFF()   GPIO_ResetBits(LCD_BL_PORT, LCD_BL_PIN)

/* ---------- FSMC 初始化 (Bank1 NOR/SRAM4 -> NE1) ---------- */
static void LCD_FSMC_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
    FSMC_NORSRAMTimingInitTypeDef  readWriteTiming;

    /* 使能时钟: FSMC, GPIOD, GPIOE, AFIO */
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_GPIOE |
                           RCC_APB2Periph_AFIO, ENABLE);

    /* 禁用 FSMC_NADV (把 NADV 引脚释放, 标准屏必需) */
    GPIO_PinRemapConfig(GPIO_Remap_FSMC_NADV, DISABLE);

    /*---- 数据线 D0~D3: PD0,PD1,PD14,PD15 ----*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /*---- 数据线 D4~D12: PE7~PE15 ----*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 |
                                  GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    /*---- 数据线 D13~D15: PD8,PD9,PD10 ----*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /*---- 控制线: PD4=NOE(RD), PD5=NWE(WR), PD7=NE1(CS), PD11=A16(RS) ----*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7 | GPIO_Pin_11;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /*---- 复位 PE1 / 背光 PD12: 普通推挽输出 ----*/
    GPIO_InitStructure.GPIO_Pin = LCD_RST_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LCD_RST_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = LCD_BL_PIN;
    GPIO_Init(LCD_BL_PORT, &GPIO_InitStructure);

    /*---- FSMC 时序 (来自驱动参考: AddressSetup=15, DataSetup=255) ----*/
    readWriteTiming.FSMC_AddressSetupTime      = 15;
    readWriteTiming.FSMC_AddressHoldTime       = 15;
    readWriteTiming.FSMC_DataSetupTime         = 255;
    readWriteTiming.FSMC_BusTurnAroundDuration = 15;
    readWriteTiming.FSMC_CLKDivision           = 0;
    readWriteTiming.FSMC_DataLatency           = 0;
    readWriteTiming.FSMC_AccessMode            = FSMC_AccessMode_A;

    FSMC_NORSRAMInitStructure.FSMC_Bank                  = FSMC_Bank1_NORSRAM1;
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux        = FSMC_DataAddressMux_Disable;
    FSMC_NORSRAMInitStructure.FSMC_MemoryType            = FSMC_MemoryType_SRAM;
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth       = FSMC_MemoryDataWidth_16b;
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode       = FSMC_BurstAccessMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_AsynchronousWait      = FSMC_AsynchronousWait_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity    = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode              = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive      = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation        = FSMC_WriteOperation_Enable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal            = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode          = FSMC_ExtendedMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst            = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &readWriteTiming;
    FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct     = &readWriteTiming;

    FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure);
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);
}

/* ---------- 硬件复位 ---------- */
void LCD_Reset(void)
{
    LCD_RST_LOW();
    LCD_Delay_ms(50);
    LCD_RST_HIGH();
    LCD_Delay_ms(120);
}

/* ---------- 写寄存器 ---------- */
static void LCD_WriteReg(uint8_t reg)
{
    LCD_WR_CMD(reg);
}

/* ---------- 写数据 ---------- */
static void LCD_WriteData(uint16_t data)
{
    LCD_WR_DAT(data);
}

/* ---------- ILI9341 初始化序列 ---------- */
void LCD_Init(void)
{
    LCD_FSMC_Init();
    LCD_Reset();

    LCD_WriteReg(0xCF);
    LCD_WriteData(0x00); LCD_WriteData(0x83); LCD_WriteData(0x30);

    LCD_WriteReg(0xED);
    LCD_WriteData(0x64); LCD_WriteData(0x03); LCD_WriteData(0x12); LCD_WriteData(0x81);

    LCD_WriteReg(0xE8);
    LCD_WriteData(0x85); LCD_WriteData(0x01); LCD_WriteData(0x79);

    LCD_WriteReg(0xCB);
    LCD_WriteData(0x39); LCD_WriteData(0x2C); LCD_WriteData(0x00);
    LCD_WriteData(0x34); LCD_WriteData(0x02);

    LCD_WriteReg(0xF7);
    LCD_WriteData(0x20);

    LCD_WriteReg(0xEA);
    LCD_WriteData(0x00); LCD_WriteData(0x00);

    LCD_WriteReg(0xC0);           /* Power control 1 */
    LCD_WriteData(0x26);

    LCD_WriteReg(0xC1);           /* Power control 2 */
    LCD_WriteData(0x11);

    LCD_WriteReg(0xC5);           /* VCOM control 1 */
    LCD_WriteData(0x35); LCD_WriteData(0x3E);

    LCD_WriteReg(0xC7);           /* VCOM control 2 */
    LCD_WriteData(0xBE);

    /* 0x36 存储器访问控制: 横屏 320x240, BGR */
    LCD_WriteReg(0x36);
    LCD_WriteData(0x28);

    LCD_WriteReg(0x3A);           /* 像素格式 16bit */
    LCD_WriteData(0x55);

    LCD_WriteReg(0xB1);           /* 帧率 */
    LCD_WriteData(0x00); LCD_WriteData(0x1B);

    LCD_WriteReg(0xF2);           /* 3Gamma enable */
    LCD_WriteData(0x08);

    LCD_WriteReg(0x26);           /* Gamma set */
    LCD_WriteData(0x01);

    /* 正 Gamma */
    LCD_WriteReg(0xE0);
    LCD_WriteData(0x1F); LCD_WriteData(0x1A); LCD_WriteData(0x18); LCD_WriteData(0x0A);
    LCD_WriteData(0x0F); LCD_WriteData(0x06); LCD_WriteData(0x45); LCD_WriteData(0x87);
    LCD_WriteData(0x32); LCD_WriteData(0x0A); LCD_WriteData(0x07); LCD_WriteData(0x02);
    LCD_WriteData(0x07); LCD_WriteData(0x05); LCD_WriteData(0x00);

    /* 负 Gamma */
    LCD_WriteReg(0xE1);
    LCD_WriteData(0x00); LCD_WriteData(0x25); LCD_WriteData(0x27); LCD_WriteData(0x05);
    LCD_WriteData(0x10); LCD_WriteData(0x09); LCD_WriteData(0x3A); LCD_WriteData(0x78);
    LCD_WriteData(0x4D); LCD_WriteData(0x05); LCD_WriteData(0x18); LCD_WriteData(0x0D);
    LCD_WriteData(0x38); LCD_WriteData(0x3A); LCD_WriteData(0x1F);

    LCD_WriteReg(0x2A);           /* 列地址 */
    LCD_WriteData(0x00); LCD_WriteData(0x00);
    LCD_WriteData(0x01); LCD_WriteData(0x3F);

    LCD_WriteReg(0x2B);           /* 页地址 */
    LCD_WriteData(0x00); LCD_WriteData(0x00);
    LCD_WriteData(0x00); LCD_WriteData(0xEF);

    LCD_WriteReg(0xB6);           /* 显示功能 */
    LCD_WriteData(0x0A); LCD_WriteData(0x82); LCD_WriteData(0x27); LCD_WriteData(0x00);

    LCD_WriteReg(0x11);           /* Sleep out */
    LCD_Delay_ms(120);

    LCD_WriteReg(0x29);           /* Display on */
    LCD_Delay_ms(20);

    LCD_Backlight(1);
    LCD_Clear(LCD_BLACK);
}

/* ---------- 背光开关 ---------- */
void LCD_Backlight(uint8_t on)
{
    if (on) LCD_BL_ON();
    else    LCD_BL_OFF();
}

/* ---------- 设置显示窗口 ---------- */
void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    LCD_WriteReg(0x2A);
    LCD_WriteData(x0 >> 8); LCD_WriteData(x0 & 0xFF);
    LCD_WriteData(x1 >> 8); LCD_WriteData(x1 & 0xFF);

    LCD_WriteReg(0x2B);
    LCD_WriteData(y0 >> 8); LCD_WriteData(y0 & 0xFF);
    LCD_WriteData(y1 >> 8); LCD_WriteData(y1 & 0xFF);

    LCD_WriteReg(0x2C);           /* 开始写 RAM */
}

/* ---------- 清屏 ---------- */
void LCD_Clear(uint16_t color)
{
    uint32_t i;
    LCD_SetWindow(0, 0, LCD_W - 1, LCD_H - 1);
    for (i = 0; i < (uint32_t)LCD_W * LCD_H; i++)
    {
        LCD_WR_DAT(color);
    }
}

/* ---------- 画点 ---------- */
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= LCD_W || y >= LCD_H) return;
    LCD_SetWindow(x, y, x, y);
    LCD_WR_DAT(color);
}

/* ---------- 水平线 ---------- */
void LCD_DrawHLine(uint16_t x0, uint16_t x1, uint16_t y, uint16_t color)
{
    uint16_t i;
    if (x0 > x1) { uint16_t t = x0; x0 = x1; x1 = t; }
    LCD_SetWindow(x0, y, x1, y);
    for (i = x0; i <= x1; i++) LCD_WR_DAT(color);
}

/* ---------- 垂直线 ---------- */
void LCD_DrawVLine(uint16_t x, uint16_t y0, uint16_t y1, uint16_t color)
{
    uint16_t i;
    if (y0 > y1) { uint16_t t = y0; y0 = y1; y1 = t; }
    LCD_SetWindow(x, y0, x, y1);
    for (i = y0; i <= y1; i++) LCD_WR_DAT(color);
}

/* ---------- 填充矩形 ---------- */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    uint32_t i, total = (uint32_t)w * h;
    LCD_SetWindow(x, y, x + w - 1, y + h - 1);
    for (i = 0; i < total; i++) LCD_WR_DAT(color);
}

/* ---------- 矩形框 ---------- */
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    LCD_DrawHLine(x, x + w - 1, y, color);
    LCD_DrawHLine(x, x + w - 1, y + h - 1, color);
    LCD_DrawVLine(x, y, y + h - 1, color);
    LCD_DrawVLine(x + w - 1, y, y + h - 1, color);
}

/* ---------- 显示图片 (RGB565 数组) ---------- */
void LCD_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img)
{
    uint32_t i, total = (uint32_t)w * h;
    LCD_SetWindow(x, y, x + w - 1, y + h - 1);
    for (i = 0; i < total; i++) LCD_WR_DAT(img[i]);
}
