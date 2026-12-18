#ifndef  _USER_H
#define  _USER_H 
#include "Includes.h"


//------------------外部中断-----------------------------
#define LOW  		0x00
#define HIGH 		0x40
#define DOUBLE  0x80
	

#define P00_P03_M	0x01	
#define P04_P07_M	0x02	
#define P10_P13_M	0x04	
#define P14_P17_M	0x08	
#define P20_P21_M	0x10	





//-------------------系统状态----------------------------
#define MODE_SLEEP				0// 休眠
#define MODE_WORK				1// 工作
#define MODE_CHARGE				2// 充电
#define MODE_CHAFULL			3// 充满


//-------------------电池水平----------------------------
#define BAT_LEVEL_ZERO          0
#define BAT_LEVEL_ONE           1
#define BAT_LEVEL_TWO           2
#define BAT_LEVEL_THREE         3
#define BAT_LEVEL_FOUR          4



//-------------------IO控制----------------------------
 #define VSEN_ENABLE()         	P17 = 1
 #define VSEN_DISABLE()          P17 = 0

 #define VOUT_ENABLE()         	P16 = 1
 #define VOUT_DISABLE()          P16 = 0



extern bit SYS_FirstPowerOnFg; //首次上电标志
// extern bit SYS_RefreshScreenFg;  // 刷新画面标志
extern bit SYS_keyFg;  // 中断唤醒按键  
extern bit SYS_USBDisENFlag;	//0:开启 1:关闭
extern bit SYS_DetectBatFg; //锂电激活6S后检测电池电压标志  
extern bit SYS_DischargeFg; //给其他设备充电  

extern xdata uchar SYS_FirstPowerOnCnt;  //首次上电计时

//*****************充电参数****************
extern bit SYS_ChargeFg;  // 充电开启关闭标志位
extern bit SYS_ChargeFastFg;  // 充电快速调节标志
extern xdata uchar SYS_ChargeFastCnt;  //充电快速调节计时
extern xdata uchar dither_n;   // 整数部分
extern xdata uchar dither_m;   // 余数 0~9
extern xdata uchar dither_acc;   // 误差累加器



//log 变量
extern  uint LOG_NUM_diff;  //
extern  uint LOG_NUM_1000;  //


typedef struct{
	volatile uchar WorkMode;             //工作模式 待机模式 工作模式 充电模式 充满模式
	volatile uchar LEDMode;             //LED模式 常亮、爆闪、SOS灯语
 	volatile uchar BatLevel;            //电池电量  4个灯
	volatile uchar ChargeToFullFg;		//充电到充满
	volatile uchar GotoSleepTime;           //休眠时间 ms
	volatile uchar ErrCode;             //错误码
	volatile uchar ErrCnt;             //错误	5秒关机
	volatile uchar LowPowerCnt;             //错误	低电快闪5S关机
    volatile signed char BatTemp;     //电池温度
	volatile uint USBCur;     //USB输出电流  5V 2A mA
	volatile uint ChargeDetNum;           //充电检测电压
 	volatile uint BatVoltage;          //电池计算电压 
	volatile uint LowPowerTime;           //低电量 10S进入待机模式
	volatile uint SysRunTimeCnt;     //系统时间 ms
	volatile uint BatLevel_1000;     //电池电量0~1000 
	volatile uint ChargeCur;     //充电电流 mA
	volatile uint ChargeValue;     //充电电流 mA PWM 
	volatile uint OutputVoltage;     //输出电压 V

    volatile uint dis_tick;           // 放电节流计数器（100ms）
    volatile uint chg_tick;           // 充电节流计数器（100ms）
    volatile uint need_tick;            //电量0.1%  计算需要的tick数
	
	// volatile uint logtestcnt;     //测试计数器
	// volatile uint log_bat;     //电池电压 log

}Stu_SysParm_Info;
  

extern  Stu_SysParm_Info stu_sysparm_info;



void IO_init(void);
void Enable_ExInt(void);
// void Close_ExInt(void);	

//-------------------休眠IO口配置-----------------------------
void IO_Sleep(void);


//-------------------系统休眠-----------------------------
void Box_Sleep(void);

void SystemTaskRun(void);

void BAT_SOCCalculate(void);  // 每 100ms 调用一次

//-------------------系统模式运行-----------------------------
void SysModeRun(void);

// void delay_ms(int n);


// //-------------------刷新数字函数-----------------------------
// void RefreshNum(void);

// //-------------------刷新眼镜函数-----------------------------
// void RefreshLens(void);


// //-----------------充电内容显示-----------------------------
// void ScreenShow_Charge(void);//500ms调用

// //-----------------充满内容显示-----------------------------
//  void ScreenShow_Chargefull(void);

//  //-------------------工作模式刷新电量函数-----------------------------
// void ScreenShow_Work(void);

//-------------------屏幕内容函数-----------------------------
// void ScreenShow_Content(void);

//-------------------系统参数初始化-----------------------------
void SysData_Init(void);



#endif
