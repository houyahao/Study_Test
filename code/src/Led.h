#ifndef  _led_H
#define  _led_H 1
#include "Includes.h"


//LIGHT --> P2.0  照明灯



// sbit LED_PIN = P2^0;



#define  LIGHT_OPEN        P20 = 1  //开启模式  
#define  LIGHT_OFF        P20 = 0  //关闭模式  

#define  LED_MODE_OFF        0  //关闭模式  
#define  LED_MODE_LIGHT      1  //照明模式
#define  LED_MODE_WARNING    2  //警示模式
#define  LED_MODE_SOS        3  //SOS模式



void LEDShow_Handle(void);











#endif


