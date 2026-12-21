#include "tasks.h"
#include "ili9341.h"
#include "display.h"
#include "logo.h"
#include "dht11.h"
#include "usart.h"

/*
 * Task10 —— 两个任务, 一块屏幕分上下两区
 *
 * Task_Logo : 上半屏 (y=0~119) 显示 logo, 纯图形无中文
 * Task_Info : 下半屏 (y=120~239) 显示 姓名/学号/班级 + 温湿度
 *
 * 两个任务都用 vTaskDelay 周期让出 CPU, 互不耽误。
 */

/* ===== 下半屏要显示的汉字 Unicode (来自 cnfont.h) ===== */
#define U_XING   0x59D3   /* 姓 */
#define U_MING   0x540D   /* 名 */
#define U_YANG   0x6768   /* 杨 */
#define U_LI     0x4E3D   /* 丽 */
#define U_MING2  0x660E   /* 明 */
#define U_XUE    0x5B66   /* 学 */
#define U_HAO    0x53F7   /* 号 */
#define U_BAN    0x73ED   /* 班 */
#define U_JI     0x7EA7   /* 级 */
#define U_YING   0x5E94   /* 应 */
#define U_WU     0x7269   /* 物 */
#define U_YI     0x4E00   /* 一 */
#define U_WEN    0x6E29   /* 温 */
#define U_DU     0x5EA6   /* 度 */
#define U_SHI    0x6E7F   /* 湿 */
#define U_MAO    0xFF1A   /* ：(全角冒号) */

/* 分界线 y 坐标: 上半屏 logo, 下半屏信息 */
#define SPLIT_Y   120

/* ---------- 任务A: 上半屏显示 logo (无中文) ---------- */
void Task_Logo(void *arg)
{
    (void)arg;

    while (1)
    {
        /* 上半屏底色 */
        LCD_FillRect(0, 0, LCD_W, SPLIT_Y, LCD_BLACK);

        /* logo 居中显示在上半屏 (120x120) */
        LCD_DrawImage((LCD_W - LOGO_W) / 2, 0, LOGO_W, LOGO_H, g_logo);

        /* logo 任务只需画一次, 之后让出 CPU, 每 1 秒让一次 */
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* ---------- 任务B: 下半屏显示姓名/学号/班级 + 温湿度 ---------- */
void Task_Info(void *arg)
{
    DHT11_Data d;
    uint8_t temp, humi;
    static const uint16_t s_name[]   = { U_YANG, U_LI, U_MING2 };       /* 杨丽明 */
    static const uint16_t s_class[]  = { U_YING, U_WU, U_YI, U_BAN };   /* 应物一班 */
    static const uint16_t s_lbl_xm[] = { U_XING, U_MING, U_MAO };       /* 姓名： */
    static const uint16_t s_lbl_xh[] = { U_XUE, U_HAO, U_MAO };         /* 学号： */
    static const uint16_t s_lbl_bj[] = { U_BAN, U_JI, U_MAO };          /* 班级： */
    static const uint16_t s_lbl_wd[] = { U_WEN, U_DU, U_MAO };          /* 温度： */
    static const uint16_t s_lbl_sd[] = { U_SHI, U_DU, U_MAO };          /* 湿度： */

    (void)arg;
    temp = 0;
    humi = 0;

    while (1)
    {
        /* 下半屏底色 */
        LCD_FillRect(0, SPLIT_Y, LCD_W, LCD_H - SPLIT_Y, LCD_BLUE);

        /* 第1行: 姓名：杨丽明 */
        Display_CNString(10, SPLIT_Y + 8,   s_lbl_xm, 3, LCD_WHITE,  LCD_BLUE);
        Display_CNString(64, SPLIT_Y + 8,   s_name,   3, LCD_YELLOW, LCD_BLUE);

        /* 第2行: 学号：249051191023 (ASCII) */
        Display_CNString(10, SPLIT_Y + 30,  s_lbl_xh, 3, LCD_WHITE,  LCD_BLUE);
        Display_String(64, SPLIT_Y + 30, "249051191023", LCD_YELLOW, LCD_BLUE);

        /* 第3行: 班级：应物一班 */
        Display_CNString(10, SPLIT_Y + 52,  s_lbl_bj, 3, LCD_WHITE,  LCD_BLUE);
        Display_CNString(64, SPLIT_Y + 52,  s_class,  4, LCD_YELLOW, LCD_BLUE);

        /* 每轮读一次温湿度 (DHT11 硬件时序约 20ms) */
        if (DHT11_Read(&d) == 0)
        {
            temp = d.temp_int;
            humi = d.humidity_int;
        }

        /* 第4行: 温度：xxC */
        Display_CNString(10, SPLIT_Y + 80,  s_lbl_wd, 3, LCD_WHITE, LCD_BLUE);
        Display_ASCChar(64, SPLIT_Y + 80,  '0' + temp / 10, LCD_CYAN, LCD_BLUE);
        Display_ASCChar(72, SPLIT_Y + 80,  '0' + temp % 10, LCD_CYAN, LCD_BLUE);
        Display_ASCChar(80, SPLIT_Y + 80,  'C', LCD_CYAN, LCD_BLUE);

        /* 第5行: 湿度：xx% */
        Display_CNString(10, SPLIT_Y + 104, s_lbl_sd, 3, LCD_WHITE, LCD_BLUE);
        Display_ASCChar(64, SPLIT_Y + 104, '0' + humi / 10, LCD_CYAN, LCD_BLUE);
        Display_ASCChar(72, SPLIT_Y + 104, '0' + humi % 10, LCD_CYAN, LCD_BLUE);
        Display_ASCChar(80, SPLIT_Y + 104, '%', LCD_CYAN, LCD_BLUE);

        /* 2 秒刷新一次 */
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

/* ---------- 核心任务: 初始化屏幕后创建两个显示任务 ---------- */
void Task_Core(void *arg)
{
    (void)arg;

    /* 先整屏清黑 */
    LCD_Clear(LCD_BLACK);

    /* 创建两个显示任务 (优先级相同, 各跑各的) */
    xTaskCreate(Task_Logo, "Logo", 256, NULL, 2, NULL);
    xTaskCreate(Task_Info, "Info", 256, NULL, 2, NULL);

    /* 核心任务建完就让出 CPU, 不打扰子任务 */
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}

/* ---------- main 调用的入口: 只创建核心任务 ---------- */
void Tasks_Init(void)
{
    xTaskCreate(Task_Core, "Core", 256, NULL, 3, NULL);
}
