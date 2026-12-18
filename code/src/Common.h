#ifndef  _COMMON_H
#define  _COMMON_H 1

#include "Includes.h"

#define uchar unsigned char
#define uint unsigned int
#define false 0
#define true 1

/* ==================== 按键定义(P16/P17,低电平按下) ==================== */
#define KEY_BIT_PICKUP     0x01    /* 取货按键 */
#define KEY_BIT_RESTOCK    0x02    /* 补货按键 */
#define KEY_PICKUP_PIN     P16     /* 取货按键IO */
#define KEY_RESTOCK_PIN    P17     /* 补货按键IO */
//#define 

/* ==================== 按键时间参数(10ms任务周期) ==================== */
#define KEY_DEBOUNCE_CNT   2       /* 消抖:连续2次(20ms)采样一致有效 */
#define KEY_SHORT_TH       2       /* 短按有效阈值:20ms */
#define KEY_LONG_TH        200     /* 长按阈值:2秒(补货完成) */

/* ==================== 按键事件(位标志,由KeyScan置位) ==================== */
// extern xdata uchar KeyEvent;       /* 短按事件:KEY_BIT_xxx */
// extern xdata uchar KeyLongEvent;   /* 长按事件:KEY_BIT_xxx */

/* ==================== 函数声明 ==================== */
extern void Delay_2us(uint fui_i); /* 粗略延时 */
extern void Delay_ms(uint ms);     /* 毫秒延时(内含喂狗) */
// extern void KeyScan(void);         /* 按键扫描,10ms周期调用 */

#endif
