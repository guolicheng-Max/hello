#ifndef __DISPLAY_H
#define __DISPLAY_H
#include "stm32f10x.h"

/*
 * 显示工具模块: 在中文字库/ASCII字库上取点阵, 画到 ILI9341
 * 字库是作业专用的小字库 (只含需要的汉字和数字), 在 cnfont.h / asciifont.h
 */
void Display_CNChar(uint16_t x, uint16_t y, uint16_t unicode, uint16_t color, uint16_t bg);
void Display_ASCChar(uint16_t x, uint16_t y, uint8_t ch, uint16_t color, uint16_t bg);
void Display_String(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg);
void Display_CNString(uint16_t x, uint16_t y, const uint16_t *unicodes, uint16_t len, uint16_t color, uint16_t bg);

#endif
