#include "display.h"
#include "ili9341.h"
#include "cnfont.h"
#include "asciifont.h"

/*
 * 显示工具: 从点阵字库取字模画到屏幕
 * 中文字库: 16x16, 每个字32字节 (16行 x 2字节)
 * ASCII字库: 8x16, 每个字16字节
 */

/* ---------- 显示一个 ASCII 字符 (8x16) ---------- */
void Display_ASCChar(uint16_t x, uint16_t y, uint8_t ch, uint16_t color, uint16_t bg)
{
    uint8_t i, j;
    const uint8_t *p = 0;

    for (i = 0; i < ASCIIFONT_COUNT; i++)
    {
        if (g_asciifont[i].ch == ch)
        {
            p = g_asciifont[i].data;
            break;
        }
    }
    if (p == 0) return;              /* 字库里没有就跳过 */

    for (i = 0; i < 16; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if (p[i] & (0x80 >> j))
                LCD_DrawPixel(x + j, y + i, color);
            else
                LCD_DrawPixel(x + j, y + i, bg);
        }
    }
}

/* ---------- 显示一个汉字 (16x16) ---------- */
void Display_CNChar(uint16_t x, uint16_t y, uint16_t unicode, uint16_t color, uint16_t bg)
{
    uint8_t i, j, found = 0;
    const uint8_t *p = 0;

    for (i = 0; i < CNFONT_COUNT; i++)
    {
        if (g_cnfont[i].index == unicode)
        {
            p = g_cnfont[i].data;
            found = 1;
            break;
        }
    }
    if (!found) return;              /* 字库里没有就跳过 */

    for (i = 0; i < 16; i++)
    {
        uint16_t row = (uint16_t)(p[i * 2] << 8) | p[i * 2 + 1];
        for (j = 0; j < 16; j++)
        {
            if (row & (0x8000 >> j))
                LCD_DrawPixel(x + j, y + i, color);
            else
                LCD_DrawPixel(x + j, y + i, bg);
        }
    }
}

/* ---------- 显示 ASCII 字符串 ---------- */
void Display_String(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg)
{
    while (*str)
    {
        Display_ASCChar(x, y, (uint8_t)*str, color, bg);
        x += 8;
        str++;
    }
}

/* ---------- 显示一串汉字 ---------- */
void Display_CNString(uint16_t x, uint16_t y, const uint16_t *unicodes, uint16_t len,
                      uint16_t color, uint16_t bg)
{
    uint16_t i;
    for (i = 0; i < len; i++)
    {
        Display_CNChar(x, y, unicodes[i], color, bg);
        x += 16;
    }
}
