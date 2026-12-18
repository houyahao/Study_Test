#ifndef  _DISPLAY_H
#define  _DISPLAY_H 1
#include "Includes.h"


/* ==================== LED接口IO ==================== */

#define LED1_OPEN	P11 = 1    
#define LED2_OPEN	P12 = 1     
#define LED3_OPEN	P14 = 1     
#define LED4_OPEN	P15 = 1     

#define LED1_CLOSE	P11 = 0    
#define LED2_CLOSE	P12 = 0     
#define LED3_CLOSE	P14 = 0     
#define LED4_CLOSE	P15 = 0     

//-------------------屏幕内容显示-----------------------------
void ScreenShow_Content(void);  //100ms调用



#endif
