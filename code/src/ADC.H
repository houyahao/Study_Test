#ifndef  _ADC_H
#define  _ADC_H 1

#include "Includes.h"

/* ==================== ADC参考电压选择 ==================== */
#define ADC_REF_VDD      0   /* VDD作为参考电压 */
#define ADC_REF_4096     1   /* 内部基准4.096V */
#define ADC_REF_3072     2   /* 内部基准3.072V */
#define ADC_REF_2048     3   /* 内部基准2.048V */
#define ADC_REF_1024     4   /* 内部基准1.024V */

													/*		0：选择VDD做参考电压
注意：选择内部基准时，					1：选择内部4.096V基准做参考电压								
VDD要大于内部基准电压0.7V以上		2：选择内部3.072V基准做参考电压		
																3：选择内部2.048V基准做参考电压		*/
#define BASE_VDD			0
#define BASE_4096			1
#define BASE_3072			2
#define BASE_2048			3
#define BASE_1024			4

/* ==================== ADC通道枚举 ==================== */
typedef enum
{
    ADC_CHN_00 = 0x00,      /* AIN0  - P00 */
    ADC_CHN_01 = 0x01,      /* AIN1  - P01 */
    ADC_CHN_02 = 0x02,      /* AIN2  - P02 */
    ADC_CHN_03 = 0x03,      /* AIN3  - P03 */
    ADC_CHN_04 = 0x04,      /* AIN4  - P04 */
    ADC_CHN_05 = 0x05,      /* AIN5  - P05 */
    ADC_CHN_06 = 0x06,      /* AIN6  - P06 */
    ADC_CHN_07 = 0x07,      /* AIN7  - P07 */
    ADC_CHN_16 = 0x10,      /* AIN16 - P20 */
    ADC_CHN_17 = 0x11,      /* AIN17 - P21 */
    ADC_CHN_OP = 0x1C,      /* OP输出通道(内部) */
    ADC_CHN_VSS = 0x1D,     /* 内部VSS通道 */
    ADC_CHN_VDD = 0x1E,     /* 1/4 VDD通道 */
    ADC_CHN_INNER = 0x1F,   /* 1/2内部基准通道 */
} ADC_CHN_ENUM;
/* ==================== ADC采样配置 ==================== */
#define ADC_SMP_NUM      20  /* 采样次数(用于滤波) */
#define ADC_DIS_NUM      5   /* 丢弃最大和最小的个数 */
#define ADC_CLK_DIV      0   /* ADC时钟分频(0-7, 对应1-128分频) */
/* ==================== 采样通道定义 ==================== */
// #define ADCCH_ISENSE     7    /* P07电机电流采样通道AIN7 */
// #define ADCCH_MOTOR     0x11    /* P21电机电流采样通道AIN17 */
#define ADCCH_VIN     0x05    /*P05电压通道AIN5 */
#define ADCCH_BAT     0x03    /* P03电池电压通道AIN3 */
#define ADCCH_VDD     0x1E    /* 1/4 VDD channel, used for low-voltage battery detect */
#define ADCCH_C_USB    0x11    /* P21充电电流采样通道AIN17 */
#define ADCCH_DIS_USB      0X04  //放电电流采样通道AIN4
#define ADCCH_BATNTC     0x00    /* P00电池温度通道AIN0 */
#define ADCCH_VOUT     0x06    /* P06输出电压采样通道AIN6 */

// #define ADCCH_BATVOLTAGE     P03F_O//0x03    /* P03电池电压通道AIN3 */
// #define ADCCH_BATTEMP     0x00    /* P05电池温度通道AIN5 */

/* ==================== NVR4中存储ADC校准参数的起始地址 ==================== */
#define NVR4_ADC_CAL_ADDR  0x620


//   /*

//   3.15V-4.20

//   电量指示   电压范围（V）  说明

//   100% ~ 75%  4.20 ~ 3.90 满电到高电量，电压下降较快

//   75% ~ 50%  3.90 ~ 3.70 放电平台区，电压较平稳

//   50% ~ 25%  3.70 ~ 3.40 电量中等偏低，电压缓慢下降

//   25% ~ 0%   3.40 ~ 3.15 低电量，电压迅速跌落，需提醒充电

//   */
// #define BAT_VOLTAGE_ZERO          1090 //3.15
// #define BAT_VOLTAGE_ONE           1176 //3.40 ~ 3.15  //347
// #define BAT_VOLTAGE_TWO           1284 //3.70 ~ 3.40
// #define BAT_VOLTAGE_THREE         1354 //3.90 ~ 3.70
// #define BAT_VOLTAGE_FOUR          1458 //4.20 ~ 3.90
// #define BAT_VOLTAGE_FULL          1460//	

#define BAT_CHARGE_DET_NUM          3500//

// #define BAT_INTERNAL_R          111//mR




/* ==================== 函数声明 ==================== */
extern uint ADC_GetValue(uchar ch, uchar vref);  /* 获取ADC值(12位) */
// extern void IsenseAdcDet(void);                  /* 电机电流采样,1ms周期调用 */

//-------------------电池电压检测-----------------------------
//VBAT_DET AN3 P03 10MS检测一次
void BATVoltage_Check(void);

//-------------------电池NTC检测-----------------------------
void BATNtcDet(void);

//-------------------充电状态检测-----------------------------
void ChargeState_Det(void); 

//-------------------充电电流检测-----------------------------
void Charge_CurrentDet(void);       // 1ms 检测一次

//-------------------USB电流检测-----------------------------
void USB_CurrentDet(void);  //10ms检测一次


//-------------------输出电压检测-----------------------------
// 12位ADC，基准 4.096V，1 LSB = 1 mV（ADC脚上的电压，即分压中点电压）
// VOUT 经 10K/10K 分压，ADC采中点电压：VOUT(mV) = tempadc × (10000+10000)/10000 = tempadc × 2
void OutputVoltageDet(void);

//-------------------电机电流检测-----------------------------
// void MotorCurrent_Check(void); 
void Adc_trimDo(void);



#endif
