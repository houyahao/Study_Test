#ifndef  _KEY_H
#define  _KEY_H 
#include "Includes.h"


extern  bit KeyFlag_1;
extern  bit ShortKeyFlag_1;
extern  bit LongKeyFlag_1;
extern  bit KeyWakeLock_1;   //低功耗唤醒时按键仍按着,锁住按键检测,松手不产生短按/长按

#define KEY_STATE_1        P01


#define SET         (1)     
#define RESET       (0)     //


#define DEBOUNCE_TIME   (3)     //消抖时间  单位10ms
#define LONG_PRESS_TIME  (200)  //长按时间 单位10ms



void KeyJudge_1(void);


// void Key_Init(void);                /* 按键初始化函数 */
void KeyEvent_Handle(void);////按键处理事件




#endif
