#include "Common.h"

/* ==================== 按键事件标志 ==================== */
// xdata uchar KeyEvent = 0;         /* 短按事件 */
// xdata uchar KeyLongEvent = 0;     /* 长按事件 */

/* ==================== 粗略延时(约2us一次循环) ==================== */
void Delay_2us(uint fui_i)
{
        while(fui_i--);
}

/* ==================== 毫秒延时(内含喂狗) ==================== */
void Delay_ms(uint ms)
{
        while(ms--)
        {
                Delay_2us(1400);
                WDT_OPEN;         /* 喂看门狗 */
        }
}

/* ==================== 按键扫描 ====================
* 功能: 扫描取货/补货两个按键(低电平按下),完成消抖、
*       短按检测(按下后释放)、长按检测(按住2秒触发一次)
* 调用: 10ms任务周期
* 输出: KeyEvent 置位KEY_BIT_xxx表示对应键短按
*       KeyLongEvent 置位KEY_BIT_xxx表示对应键长按
* 说明: 事件标志由应用层处理后清零
*=========================================================*/
// void KeyScan(void)
// {
//         static uchar KeyDebounceCnt = 0;  /* 消抖计数 */
//         static uchar KeyStable = 0;       /* 消抖后的稳定键值 */
//         static uchar KeyPressMask = 0;    /* 本次按下的键位 */
//         static uchar KeyHoldCnt = 0;      /* 按住时间计数(10ms单位) */
//         static bit KeyLongFired = 0;      /* 本次长按已触发标志 */
//         uchar raw;                        /* 当前采样键值 */

//         /* 采样按键:低电平表示按下 */
//         raw = 0;
//         if(KEY_PICKUP_PIN == 0)  raw |= KEY_BIT_PICKUP;
//         if(KEY_RESTOCK_PIN == 0) raw |= KEY_BIT_RESTOCK;

//         /* ----- 消抖处理:连续KEY_DEBOUNCE_CNT次采样一致才更新 ----- */
//         if(raw == KeyStable)
//         {
//                 KeyDebounceCnt = 0;
//         }
//         else
//         {
//                 KeyDebounceCnt++;
//                 if(KeyDebounceCnt >= KEY_DEBOUNCE_CNT)
//                 {
//                         KeyDebounceCnt = 0;
//                         if(raw)                    /* 新按下 */
//                         {
//                                 KeyStable = raw;
//                                 KeyPressMask = raw;
//                                 KeyHoldCnt = 0;
//                                 KeyLongFired = 0;
//                         }
//                         else                       /* 释放 */
//                         {
//                                 /* 未触发过长按且按住超过短按阈值 -> 短按事件 */
//                                 if((!KeyLongFired) && (KeyHoldCnt >= KEY_SHORT_TH))
//                                 {
//                                         KeyEvent |= KeyPressMask;
//                                 }
//                                 KeyStable = 0;
//                         }
//                 }
//         }

//         /* ----- 长按检测 ----- */
//         if(KeyStable)
//         {
//                 if(KeyHoldCnt < 255) KeyHoldCnt++;
//                 if((!KeyLongFired) && (KeyHoldCnt >= KEY_LONG_TH))
//                 {
//                         KeyLongFired = 1;
//                         KeyLongEvent |= KeyPressMask;   /* 长按事件只触发一次 */
//                 }
//         }
// }
