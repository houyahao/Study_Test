#ifndef  _Timer_H
#define  _Timer_H 1
#include "Includes.h"

/* ==================== 系统时基标志(Timer0中断置位,任务中清零) ==================== */
extern bit SystemTimeFlag_1ms;    /* 1ms标志 */
extern bit SystemTimeFlag_10ms;   /* 10ms标志 */
extern bit SystemTimeFlag_100ms;  /* 100ms标志 */
extern bit SystemTimeFlag_200ms;  /* 200ms标志 */

/* ==================== 函数声明 ==================== */
extern void Timer0Init(void);     /* Timer0初始化,0.5ms中断 */
void Timer1Init(void);

#endif
