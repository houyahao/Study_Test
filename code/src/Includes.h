#ifndef  _INCLUDES_H
#define  _INCLUDES_H 1

#include "Common8230.h"    /* 芯片寄存器+GPIO配置宏+数据类型(须最先包含) */
#include "Common.h"        /* 公共定义:延时/按键 */
#include "main.h"          /* 应用层:系统状态/故障码/时间参数 */
#include "Timer.h"         /* 系统时基 */
#include "Display.h"       /* 74HC595数码管显示 */
// #include "Motor.h"         /* 电机H桥控制 */
#include "ADC.h"           /* ADC电流采样 */
// #include "Store.h"         /* NVR数量存储 */
#include "uart.h"          /* 串口升级 */
#include "intrins.h"

#include "stdlib.h"	
#include "Led.h"

#include "Key.h"
#include "User.h"
#include "Protect.h"
// #include "oled.h"
// #include "bmp.h"
#include "charge.h"

#define uint8_t     unsigned char
#define uint16_t    unsigned int
#define uint32_t    unsigned long






#endif