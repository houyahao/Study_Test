#ifndef  _PROTECT_H
#define  _PROTECT_H 

#include "Includes.h"


//------------------系统变量-----------------------------
#define ERROR_OFF		        0//无错误
#define ERROR_BAT_OVERTEMP		1//电池过热保护			F4      //下边显示  70℃ 45℃
#define ERROR_BATNTC_OPEN		2//电池NTC线断开警示		F5
#define ERROR_CHA_BAT_TEMP		3//充电温度错误				NC   0~45℃
#define ERROR_DIS_BAT_TEMP		4//放电温度错误				ND    -20~55℃


//-------------------错误检测-----------------------------
void ErrorCheck(void);


//-------------------错误处理-----------------------------
void ErrorHandle(void);








#endif
