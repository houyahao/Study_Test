#include "Timer.h"

/* ==================== 系统时基变量 ==================== */
static uint SystemTimeCnt = 0;       /* 0.5ms计数器,0-399循环 */
bit SystemTimeFlag_1ms = 0;           /* 1ms标志 */
bit SystemTimeFlag_10ms = 0;          /* 10ms标志 */
bit SystemTimeFlag_100ms = 0;         /* 100ms标志 */
bit SystemTimeFlag_200ms = 0;         /* 200ms标志 */

/* ==================== Timer0初始化 ====================
* 功能: Timer0模式1(16位定时器),24MHz系统时钟12分频(2MHz),
*       重装值0xFC18(64536),每1000个机器周期溢出一次,
*       即0.5ms中断一次,作为系统时基
*=========================================================*/
void Timer0Init(void)
{
        TMOD &= 0xF0;               /* 清除Timer0配置位 */
        TMOD |= 0x01;               /* 模式1: 16位定时器 */
        TL0 = 0x18;                 /* 0.5ms初值低8位 */
        TH0 = 0xFC;                 /* 0.5ms初值高8位 */
        TF0 = 0;                    /* 清溢出标志 */
        ET0 = 1;                    /* 使能Timer0中断 */
        EA  = 1;                    /* 开总中断 */
        TR0 = 1;                    /* 启动Timer0 */
}

/* ==================== Timer0中断服务函数 ====================
* 功能: 0.5ms中断一次,SystemTimeCnt按0.5ms计数(0-399),
*       产生1ms/10ms/100ms/200ms任务标志
*=========================================================*/
void Timer0_IRQHandler(void)  interrupt  1
{
        TL0 = 0x18;                 /* 重装初值低8位 */
        TH0 = 0xFC;                 /* 重装初值高8位 */

        if(SystemTimeCnt < 399)
        {
                SystemTimeCnt++;
        }
        else
        {
                SystemTimeCnt = 0;
                SystemTimeFlag_200ms = 1;         /* 200ms */
        }
        if(!(SystemTimeCnt % 2))
        {
                SystemTimeFlag_1ms = 1;           /* 1ms */
        }
        if(!(SystemTimeCnt % 20))
        {
                SystemTimeFlag_10ms = 1;          /* 10ms */
        }
        if(!(SystemTimeCnt % 200))
        {
                SystemTimeFlag_100ms = 1;         /* 100ms */
        }
}


/* ==================== Timer1初始化 ====================
* 功能: 24MHz系统时钟12分频(2MHz计数节拍,0.5us/计数),
*       30us = 60个计数,模式2(8位自动重载,见手册11.2.3),
*       溢出硬件自动从TH1重装TL1,无需在ISR中赋初值
*=========================================================*/
void Timer1Init(void)
{
        TMOD &= 0x0F;               /* 清Timer1配置位,不动Timer0 */
        TMOD |= 0x20;               /* 模式2: 8位自动重载 */
        TH1 = 256 - 60;             /* 196=0xC4,重载值:60*0.5us=30us */
        TL1 = TH1;                  /* 首个周期也精确 */
        TF1 = 0;                    /* 清溢出标志 */
        INT_TIME1;                  /* ET1=1;EA=1 */
        TR1 = 1;                    /* TIME1_OPEN,启动Timer1 */
}

/* ==================== Timer1中断服务函数 ====================
* 功能: 30us中断一次,TF1中断响应后自动清零,无需重装初值
* 注意: 33.3kHz中断频率,中断体内代码+进出中断开销
*       必须控制在5us以内,耗时操作放主循环
*=========================================================*/
void Timer1_IRQHandler(void)  interrupt  3
{
//        stu_sysparm_info.logtestcnt++;
    uchar d;

	if(SYS_ChargeFastFg == 1)
	{
        dither_acc += dither_m;
        if(dither_acc >= 10)
        {
            dither_acc -= 10;
            d = dither_n + 1;
        }
        else
        {
            d = dither_n;
        }

        // ========== 更新 PWM 占空比 ==========
        ChargeRun(d);
	}


}
