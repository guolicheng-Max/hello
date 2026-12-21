#ifndef __ILI9341_H
#define __ILI9341_H
#include "stm32f10x.h"

/*
 * ILI9341 显示屏驱动 —— 标准库版本 (适配野火指南者原理图)
 * 接线 (FSMC 16位并口, Bank1 NOR/SRAM):
 *   DB0~DB15  = FSMC_D0~D15  -> PD14/PD15/PD0/PD1/PE7~PE15/PD8~PD10
 *   LCD_CS    = FSMC_NE1     -> PD7
 *   LCD_RD    = FSMC_NOE     -> PD4
 *   LCD_WR    = FSMC_NWE     -> PD5
 *   LCD_RS    = FSMC_A16     -> PD11   (命令/数据选择)
 *   LCD_RST   = PE1          (复位, 普通GPIO)
 *   LCD_BL    = PD12         (背光, 普通GPIO)
 * FSMC 地址:
 *   命令地址 = 0x60000000 (A16=0)
 *   数据地址 = 0x60020000 (A16=1)
 */

/* 屏幕尺寸 (横屏使用: 宽320 高240) */
#define LCD_W  320
#define LCD_H  240

/* 常用颜色 (RGB565) */
#define LCD_BLACK    0x0000
#define LCD_WHITE    0xFFFF
#define LCD_RED      0xF800
#define LCD_GREEN    0x07E0
#define LCD_BLUE     0x001F
#define LCD_YELLOW   0xFFE0
#define LCD_CYAN     0x07FF
#define LCD_MAGENTA  0xF81F
#define LCD_GRAY     0x8410

/* 底层写命令/数据 (通过 FSMC 映射地址直接写) */
#define LCD_WR_CMD(cmd)   (*(volatile uint16_t *)0x60000000 = (uint16_t)(cmd))
#define LCD_WR_DAT(dat)   (*(volatile uint16_t *)0x60020000 = (uint16_t)(dat))

void LCD_Init(void);
void LCD_Reset(void);
void LCD_Clear(uint16_t color);
void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void LCD_DrawHLine(uint16_t x0, uint16_t x1, uint16_t y, uint16_t color);
void LCD_DrawVLine(uint16_t x, uint16_t y0, uint16_t y1, uint16_t color);
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void LCD_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img);
void LCD_Backlight(uint8_t on);

#endif
