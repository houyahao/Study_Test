#include "ADC.h"


/* ==================== 全局变量(ADC校准) ==================== */
INT8U xdata adc_cal_buf[24];    /* ADC校准参数缓冲区(24字节) */
INT8S xdata adc_ksign;          /* K值符号位 */
INT16S xdata adc_kdata;         /* K值数据 */
INT8S xdata adc_ofs;            /* OFFSET偏移值 */
INT8U xdata adc_bgp;            /* BandGap基准值 */


// NTC 100K B3950, -25°C ~ 100°C, 步进 1°C
// ADC 12位, 参考电压 4V, 串联电阻 100kΩ (上拉), NTC 接地
// 基于 Rnor 典型值计算，四舍五入取整
uint code  adc_table_ntc_100k_3950[] = {
    3805, 3788, 3771, 3753, 3734, 3714, 3694, 3672, 3650, 3627, // -25°C ~ -16°C
    3603, 3578, 3552, 3526, 3498, 3470, 3440, 3410, 3379, 3347, // -15°C ~ -6°C
    3314, 3280, 3245, 3210, 3173, 3136,                         // -5°C ~ 0°C
    3098, 3059, 3020, 2980, 2939, 2896, 2854, 2812, 2770, 2726, // 1°C ~ 10°C
    2682, 2638, 2593, 2548, 2503, 2459, 2414, 2366, 2321, 2275, // 11°C ~ 20°C
    2229, 2182, 2137, 2092, 2048,                               // 21°C ~ 25°C
    2003, 1959, 1914, 1870, 1827, 1784, 1741, 1699, 1658, 1617, // 26°C ~ 35°C
    1576, 1536, 1497, 1459, 1422, 1384, 1348, 1312, 1277, 1243, // 36°C ~ 45°C
    1209, 1176, 1144, 1112, 1081, 1051, 1022,  993,  966,  938, // 46°C ~ 55°C
     911,  885,  860,  836,  812,  788,  766,  744,  722,  701, // 56°C ~ 65°C
     681,  661,  642,  624,  605,  588,  571,  554,  538,  522, // 66°C ~ 75°C
     507,  493,  478,  465,  451,  438,  425,  413,  402,  390, // 76°C ~ 85°C
     379,  368,  357,  347,  337,  328,  319,  310,  301,  293, // 86°C ~ 95°C
     284,  276,  269,  261,  254                                // 96°C ~ 100°C
};


/**
 * @brief  将ADC值转换为整数温度（°C）
 * @param  adc : 12位ADC采样值（0~4095）
 * @return 温度值，范围 -25 ~ 100
 * @note   使用二分查找在单调递减的ADC表中定位最接近的索引
 */
static int adc_to_temp(uint16_t  adc)
{
    const int TABLE_SIZE = 126;          // -25°C ~ 100°C，共126个点
    const int MIN_TEMP = -25;            // 起始温度
    int low = 0;
    int high = TABLE_SIZE - 1;
    int index;

    // 处理越界：ADC大于等于最大表值（最低温度），或小于等于最小表值（最高温度）
    if (adc >= adc_table_ntc_100k_3950[0])
        return MIN_TEMP;                              // ≤ -25°C
    if (adc <= adc_table_ntc_100k_3950[TABLE_SIZE - 1])
        return MIN_TEMP + TABLE_SIZE - 1;             // ≥ 100°C


    // 二分查找
    while (low <= high)
    {
        int mid = (low + high) / 2;
        if (adc_table_ntc_100k_3950[mid] == adc)
        {
            return MIN_TEMP + mid;   // 精确匹配
        }
        else if (adc_table_ntc_100k_3950[mid] < adc)
        {
            // 表中值偏小 → 当前温度偏高，去左半区（递减数组）
            high = mid - 1;
        }
        else
        {
            // 表中值偏大 → 当前温度偏低，去右半区
            low = mid + 1;
        }
    }

    // 未精确匹配时，low为第一个小于adc的索引（较高温度），high为最后一个大于adc的索引（较低温度）
    // 选择与adc差值更小的那个索引
    if (low >= TABLE_SIZE)
        index = high;
    else if (high < 0)
        index = low;
    else
    {
        int diff_low  = adc - adc_table_ntc_100k_3950[low];   // 表中值更小，差值可能为正
        int diff_high = adc_table_ntc_100k_3950[high] - adc;  // 表中值更大，差值可能为正
        index = (diff_high <= diff_low) ? high : low;
    }

    return MIN_TEMP + index;
}





/* ==================== 内部延时(等待ADC稳定) ==================== */
static void ADC_Delay(void)
{
    INT8U j;
    for(j = 0; j < 30; ++j);
}

/* ==================== NVR读取校准数据 ====================
* 功能: 从NVR4扇区读取出厂ADC校准参数
* 参数: buf: 缓冲区指针  SectorAddr: NVR起始地址  len: 长度
*=========================================================*/
static void ADC_ReadNvrCal(INT8U *buf, INT16U SectorAddr, INT16U len)
{
    INT16U i = 0;

    FSCMD = NVR_READ;
    for(i = 0; i < len; ++i)
    {
        FSPTSL = (SectorAddr & 0xFF);
        FSPTSH = ((SectorAddr >> 8) & 0xFF);
        ++SectorAddr;
        buf[i] = FSDAT;
    }
}




xdata uchar ADC_OFSCAL[5]={0};//5 个基准的零点偏移标定值
xdata uchar ADC_OFS_CALEN=0;//ADC 零点校准值(0=不使能, 1=使能)
 //------------ADC 采集-----------------------
//获取一次 ADC 转换结果(12位)
uint  ADC_GetValue(uchar ch,uchar vref)
{
	static bit ReadNvr4Flag=1;
  int ret=0,raw_adc=0;
	static uchar lastvref,timeoutcnt=100;
  
	 /* 首次调用从NVR4读取校准参数 */
	if(ReadNvr4Flag)
	{
		ReadNvr4Flag=0;
    ADC_ReadNvrCal(adc_cal_buf, NVR4_ADC_CAL_ADDR, 24);
//		
//		UART_Init(UART_MODE_TX);           /* UART 切换为发送 */
//		for(ret=0;ret<24;ret++)
//		  uart_print("[%d]=0X%X ",ret,(uint)adc_cal_buf[ret]);
//		UART_Init(UART_MODE_RX);           /* UART 切换为接收 */
	}

    /* 配置ADC时钟和采样时间 */
    ADCON = (0 << 1);
    ADCFG = (0x07 << 3);
    switch(vref)
    {
        case ADC_REF_VDD:
            ADCFG &= 0x3F;
            adc_ofs  = adc_cal_buf[0x00];
            adc_ksign = adc_cal_buf[0x01];
            adc_kdata = (adc_cal_buf[0x03] << 8) | adc_cal_buf[0x02];
            break;

        case ADC_REF_4096:
            ADCFG = (0x01 << 6) | (0x07 << 3);
            adc_bgp  = adc_cal_buf[0x04] | 0xC0;
            ADCBGP = adc_bgp;
            adc_ofs  = adc_cal_buf[0x05];
            adc_ksign = adc_cal_buf[0x06];
            adc_kdata = (adc_cal_buf[0x08] << 8) | adc_cal_buf[0x07];
            break;

        case ADC_REF_3072:
            ADCFG = (0x01 << 6) | (0x07 << 3);
            adc_bgp  = adc_cal_buf[0x09] | 0x80;
            ADCBGP = adc_bgp;
            adc_ofs  = adc_cal_buf[0x0A];
            adc_ksign = adc_cal_buf[0x0B];
            adc_kdata = (adc_cal_buf[0x0D] << 8) | adc_cal_buf[0x0C];
            break;

        case ADC_REF_2048:
            ADCFG = (0x01 << 6) | (0x07 << 3);
            adc_bgp  = adc_cal_buf[0x0E] | 0x40;
            ADCBGP = adc_bgp;
            adc_ofs  = adc_cal_buf[0x0F];
            adc_ksign = adc_cal_buf[0x10];
            adc_kdata = (adc_cal_buf[0x12] << 8) | adc_cal_buf[0x11];
            break;

        case ADC_REF_1024:
            ADCFG = (0x01 << 6) | (0x07 << 3);
            adc_bgp  = adc_cal_buf[0x13];
            ADCBGP = adc_bgp;
            adc_ofs  = adc_cal_buf[0x14];
            adc_ksign = adc_cal_buf[0x15];
            adc_kdata = (adc_cal_buf[0x17] << 8) | adc_cal_buf[0x16];
            break;

        default:
            break;
    }
	  ADCOFS = ADC_OFSCAL[vref];//取该基准的零点偏移
		if(ADC_OFS_CALEN)
		{
			ADCOFS=ADC_OFS_CALEN;
		}
		//ADCOFS=63;
	  ADCHS = ch;						/* 选择通道 */
	
	if(lastvref!=vref)//基准切换后需重新延时稳定
	{
		ADC_Delay();						//20us 延时等 ADC 稳定
		lastvref=vref;
		//lastch=ch;
	}
	

	      ADCON |= 0x80;
        while(ADCON & 0x80)
        {
            ADC_Delay();
            timeoutcnt--;
            if(!timeoutcnt) break;
        }
        if((ADCON & 0x80) == 0)
        {
            raw_adc = (ADCDH << 4) | (ADCDL >> 4);  
        }
				/*
				 if(adc_ksign & 0x01)
        {
            ret = raw_adc - (((long)adc_kdata * raw_adc) >>13);
        }
        else
        {
            ret = raw_adc + (((long)adc_kdata * raw_adc) >>13);
        }*/
				ret=raw_adc;
	      //ADC 超时后仍返回采样值
         if(ret < 0)     ret = 0;
         if(ret > 4095)  ret = 4095;
	return ret;
	//adcdata=(adcdata<<8)+(ADC_RESL);  
		
}


//--------------------------
uint ADC_GetAveValue(uchar ch,uchar vref)
{
	xdata uchar i;
	xdata uint retvalue=0,sum=0;
	for(i=0;i<16;i++)
	{
		sum+=ADC_GetValue(ch,vref);
	}
	retvalue=sum>>4;
	return retvalue;
}
#define 	ADCOFS_NORMAL_1024 			-57							//该基准下 ADCOFS 的标定初值
#define 	ADCOFS_NORMAL_2048 			-34							//该基准下 ADCOFS 的标定初值
#define 	ADCOFS_NORMAL_3072 			-25							//该基准下 ADCOFS 的标定初值
#define 	ADCOFS_NORMAL_4096 			-14							//该基准下 ADCOFS 的标定初值
#define 	ADCOFS_NORMAL_VDD 			-5							//该基准下 ADCOFS 的标定初值

//--------ADC 零点标定--------
void ADC_TRIM(uchar bgvs)
{
	 xdata uchar i;
	xdata INT8S adcofs_i;
	xdata uint adcval=0;
	
	for(i=1;i<128;i++)
	{
		ADC_OFS_CALEN=i;
		adcval=ADC_GetAveValue(ADC_CHN_VSS,bgvs);//VSS 对 VDD
		if((adcval == 0x00) || ((ADC_OFS_CALEN == 0x7f) && (adcval <= 2)))
		{
			
        switch(bgvs)
        {
          case 0:					
								adcofs_i = ( (i + ADCOFS_NORMAL_VDD) < 0 ) ? 0 : ( (i + ADCOFS_NORMAL_VDD) > 0x7F ? 0x7F : (i + ADCOFS_NORMAL_VDD) );
								break;
           case 1:					
                adcofs_i = ( (i + ADCOFS_NORMAL_4096) < 0 ) ? 0 : ( (i + ADCOFS_NORMAL_4096) > 0x7F ? 0x7F : (i + ADCOFS_NORMAL_4096) );
								break;
           case 2:					
                adcofs_i = ( (i + ADCOFS_NORMAL_3072) < 0 ) ? 0 : ( (i + ADCOFS_NORMAL_3072) > 0x7F ? 0x7F : (i + ADCOFS_NORMAL_3072) );
								break;
           case 3:					
                adcofs_i = ( (i + ADCOFS_NORMAL_2048) < 0 ) ? 0 : ( (i + ADCOFS_NORMAL_2048) > 0x7F ? 0x7F : (i + ADCOFS_NORMAL_2048) );
								break;
           case 4:					
                adcofs_i = ( (i + ADCOFS_NORMAL_1024) < 0 ) ? 0 : ( (i + ADCOFS_NORMAL_1024) > 0x7F ? 0x7F : (i + ADCOFS_NORMAL_1024) );
								break;
        }
				ADC_OFSCAL[bgvs]=(INT8U)adcofs_i;
        #if Uartdebug 
			UartInit(UART_INIT_TX);
			uart_printf("\r\n-----adcofs_i:%d---i=%d",(uint)adcofs_i,(uint)i);
			UartInit(UART_INIT_RX);
			#endif
				break;
		}else
		{
			ADC_OFSCAL[bgvs]=63;
		}
	}
	ADC_OFS_CALEN=0;
}

void Adc_trimDo(void)
{
	ADC_TRIM(ADC_REF_VDD);//VDD 基准标定
	ADC_TRIM(ADC_REF_4096);//4096 基准标定
	ADC_TRIM(ADC_REF_3072);//3072 基准标定
	ADC_TRIM(ADC_REF_2048);//2048 基准标定
	ADC_TRIM(ADC_REF_1024);//1024 基准标定
}

/* ==================== 电机电流采样 ====================
* 功能: 采样电机电流(P07/AIN7,基准2.048V),
*       每128次采样输出一次平均值到MotorI_Adc,
*       用于过流判断(4A持续1秒)
* 调用: 1ms任务周期
* 说明: 128ms平均窗口可滤除电机换向纹波和启动尖峰
*=========================================================*/
// void IsenseAdcDet(void)
// {
//     static xdata uchar cnt = 0;
//     static xdata ulong sum = 0;

//     if(cnt < 128)
//     {
//         MotorPPI_Adc = ADC_GetValue(ADCCH_ISENSE, ADC_REF_2048);
//         sum += MotorPPI_Adc;
//         cnt++;
//     }
//     else
//     {
//         MotorI_Adc = sum >> 7;      /* 128次平均值 */
//         sum = 0;
//         cnt = 0;
//     }
// }



//-------------------电池NTC检测-----------------------------
//void BATNtcDet(void) //10ms周期调用
//{
//    static xdata uchar ntccnt = 0;
//    static xdata uint  batntcsum = 0;
//    xdata uint tempadc = 0;

//    if (ntccnt < 16)
//    {

//        ntccnt++;
//        batntcsum += ADC_GetValue(ADCCH_BATTEMP, ADC_REF_4096);

//    }
//    else
//    {
//        tempadc = batntcsum >> 4;              //NTCADC
//        stu_sysparm_info.BatTemp = adc_to_temp(tempadc);       //转换NTC
//        batntcsum = 0;
//        ntccnt = 0;
//    } 
//}





// /*------------------------------------------------
//  * VBAT_DET: AN4(P04), 10ms 周期采样
//  *
//  * 说明:
//  * 1) 电池电压高于 LDO 稳压值时 VDD=3.3V, 与电池脱钩,
//  *    只能用 2.048V 基准测 AIN4(P04, 电池 1/2 分压), 量程 4.096V.
//  * 2) 电池在 3.3V 附近时 LDO 开始失稳, VDD 随电池一起下降.
//  *    当电池高出 VDD 0.7V 以上时,
//  *    2.048V 基准要求 VDD>=2.75V, 实际要 2.9V 以上才准.
//  *    (电池 3.2V 与 2.8V 采到的 ADC 完全相同,
//  *    所以 3.2V 以上就测不准.)
//  * 3) 低电量时切到 1.024V 基准(只要 VDD>1.72V),
//  *    测 "1/4 VDD"(ADCCH_VDD):
//  *        ADC = (VDD/4) / 1.024V * 4096 = VDD(mV)
//  *    直接得到 VDD 的 mV 值, 分辨率 1mV/LSB, 全量程可用.
//  *    电池电压 = VDD - LDO 压降, 用 BAT_LDO_DROP_MV 修正.
//  *    本版本实测压降接近 0, 故 BAT_LDO_DROP_MV = 0.
//  * 4) AIN4 分压电阻 1M, 实测校准系数 1.17;
//  *    两路按 BAT_SEG_MV 互切, 保证全量程精度.
//  *-----------------------------------------------------------*/
// #define BAT_SEG_MV        3300   /* 切换门限: 低于此值用 1/4VDD 通道, 高于切回 AIN4 */
// #define BAT_LDO_DROP_MV   0     /* LDO 压降(mV), "电池-VDD" 的修正量 */
// #define BAT_CAL_NUM       117    /* 分压校准系数 = 117/100 = 1.17 */
// #define BAT_CAL_DEN       100

// void BATVoltage_Check(void)
// {
//    static xdata uchar cnt = 0;
//    static xdata uint  sum = 0;
//    static xdata uint  max = 0;
//    static xdata uint  min = 0xFFFF;    // 初始化为最大
//    static xdata uchar useVddCh = 0;    /* 0: AIN4  1: 1/4VDD */

//    uint tempadc = 0;
//    uint adc_val = 0;

//    if (cnt < 18)                       // 采集18个样本
//    {
//        if (useVddCh)
//        {
//            /* 1.024V 基准测 1/4 VDD, 得到 VDD 的 mV 值 */
//            adc_val = ADC_GetValue(ADCCH_VDD, BASE_1024);
//        }
//        else
//        {
//            /* 2.048V 基准测 AIN4(电池 1/2 分压) */
//            adc_val = ADC_GetValue(ADCCH_BAT, BASE_2048);
//        }
//        sum += adc_val;                 // 累加和
//        if (adc_val > max) max = adc_val;  // 更新最大值
//        if (adc_val < min) min = adc_val;  // 更新最小值
//        cnt++;
//    }
//    else
//    {
//        /* 去掉最大最小各 1 个后取 16 次平均 */
//        tempadc = (sum - max - min) >> 4;  // 除以16

//        if (useVddCh == 0)
//        {
//            /* 2.048V 基准: 12 位满量程=4096mV, 1/2 分压需 x2, 换算成 mV */
//            /* 低于切换门限就改用 1/4VDD 通道 */
//            tempadc = (uint)(((ulong)tempadc * BAT_CAL_NUM) / BAT_CAL_DEN);
//            if (tempadc < BAT_SEG_MV) useVddCh = 1;
//        }
//        else
//        {
//            /* 1/4 VDD 通道: 1M 分压, 校准系数 1.17 */
//            tempadc = tempadc + BAT_LDO_DROP_MV;
//            /* 电池回到 3.3V 以上, LDO 恢复稳压, 切回 AIN4 通道 */
//            if (tempadc >= BAT_SEG_MV) useVddCh = 0;
//        }

//        stu_sysparm_info.BatVoltage = tempadc;
//        SYS_BatLevelFg = 1;

//        /* 清统计量, 准备下一轮采样 */
//        sum = 0;
//        max = 0;
//        min = 0xFFFF;
//        cnt = 0;

//    }


// }





//-------------------NTC检测-----------------------------
void BATNtcDet(void) //10ms调用一次
{
    // static xdata uchar ntccnt = 0;
    // static xdata uint  batntcsum = 0;
    static  uchar cnt = 0;
    static  uint  sum = 0;
    uint tempadc = 0;

    if (cnt < 4)
    {
	
        cnt++;
        sum += ADC_GetValue(ADCCH_BATNTC, BASE_VDD);

    }
    else  
    { 
        tempadc = sum >> 2;              //NTCADC
        // if(tempadc >= 3805)  //NTC鏂?寮�
        // {
        //     if(!ErrState)
        //     {
        //         ErrState = ERROR_BATNTC_OPEN;
        //     }
        //     stu_sysparm_info.BatTemp = -25;       //杞?鎹?NTC
        // }
        // else
        // {
        //     if(ErrState == ERROR_BATNTC_OPEN)
        //     {
        //         SYS_USBDisENFlag = 0;    //寮�鍚?鏀剧數
        //         ErrState = ERROR_OFF;
        //     }
        //     stu_sysparm_info.BatTemp = adc_to_temp(tempadc);       //杞?鎹?NTC

        // }

        stu_sysparm_info.BatTemp = adc_to_temp(tempadc);       //杞?鎹?NTC
        sum = 0;
        cnt = 0;
    } 
}

//-------------------电池电压检测-----------------------------
//VBAT_DET AN3 P03 10MS检测一次
//VREF_VDD = 4V，12位ADC
void BATVoltage_Check(void)
{
    static xdata uchar   cnt = 0;
    static xdata uint sum = 0;      // 
    static xdata uint    max = 0;
    static xdata uint    min = 0xFFFF;  // 初始化为最大

    uint tempadc = 0;
    uint adc_val = 0;

    if (cnt < 18)                       // 采集18个样本
    {
        adc_val = ADC_GetValue(ADCCH_BAT, BASE_4096);;
        sum += adc_val;                 // 累加和
        if (adc_val > max) max = adc_val;  // 更新最大值
        if (adc_val < min) min = adc_val;  // 更新最小值
        cnt++;
    }
    else
    {
        // 去掉一个最大值和一个最小值，剩下16个样本求平均
        tempadc = (uint)((sum - max - min) >> 4);  // 除以16

        // VREF由5V改为4V：原系数695 * 4/5 = 556
        stu_sysparm_info.BatVoltage = (uint16_t)((uint32_t)tempadc * 570 / 100)-100;

    //    stu_sysparm_info.log_bat = tempadc;

        // 重置状态，准备下一轮
        sum = 0;
        max = 0;
        min = 0xFFFF;
        cnt = 0;
    }

    
}

//-------------------充电状态检测-----------------------------
// 12位ADC，基准 4.096V，1 LSB = 1 mV（ADC脚上的电压，即1K上的电压）
// VIN 经 2K/1K 分压，ADC采1K电压：VIN(mV) = tempadc × (2000+1000)/1000 = tempadc × 3
void ChargeState_Det(void)
{

    static xdata uchar cnt = 0;
    static xdata ulong sum = 0;
    xdata uint tempadc = 0;

    if (cnt < 8)
    {
        cnt++;
        sum += ADC_GetValue(ADCCH_VIN, BASE_4096);
    }
    else
    {
        tempadc = sum >> 3;              // 8次采样取平均(1K上的电压,mV)
        stu_sysparm_info.ChargeDetNum = (uint)((uint32_t)tempadc * 300 / 100);   // ×3 得到VIN(mV)
        sum = 0;
        cnt = 0;

    } 


}




// // //-------------------充电电流检测-----------------------------

#define CLAMP_PT         4         // 单拍(1ms)最大允许跳变，根据实际电流变化率调整
  
void Charge_CurrentDet(void)       // 1ms 检测一次
{
    static xdata uint  y16  = 0;   // 保存 16*y，用于保留小数、消除死区
    static xdata uchar init = 0;   // 首拍初始化标志
    uint x = ADC_GetValue(ADCCH_C_USB, BASE_2048); // 读取当前 ADC
    uint y;
    int  d;

    // 1. 首拍初始化：直接把当前值作为初始滤波值，避免上电从 0 慢慢爬
    if (!init) 
    { 
        y16  = (uint)x << 4; 
        init = 1; 
        stu_sysparm_info.ChargeCur = x; 
        return; 
    }
    
    y = y16 >> 4;  // 获取当前的滤波整数值

    // 2. 野值限幅：1ms 内最多只认 CLAMP_PT 的变化
    d = (int)x - (int)y;
    if      (d >  CLAMP_PT)  x = y + CLAMP_PT;
    else if (d < -CLAMP_PT)  x = y - CLAMP_PT;

    // 3. 一阶 IIR 滤波 (α = 1/16，时间常数 16ms)
    y16 = y16 - (y16 >> 4) + x;
    
    // 4. 输出更新（0 ~ 75 范围）
    stu_sysparm_info.ChargeCur = y16 >> 4;
    
}



//-------------------USB电流检测-----------------------------
// 12位ADC，基准 2.048V：1 LSB = 2048mV / 4096 = 0.5 mV
// 采样电阻 30mΩ：I(mA) = ADC码 × 0.5mV / 30mΩ = ADC码 × 50 / 3 ≈ 16.67 mA/码
void USB_CurrentDet(void)  //10ms检测一次
{
    static  uchar cnt = 0;
    static  uint sum = 0;
    uint tempadc = 0;
    uint32_t ma = 0;

    // if(USBCurrValueResetFg)
    // {
    //     USBCurrValueResetFg = 0;
    //     usbcursum = 0;
    //     usbcurcnt = 0;
    // }

    if (cnt < 16)
    {
        cnt++;
        sum += ADC_GetValue(ADCCH_DIS_USB, BASE_2048);

    }
    else
    {
        tempadc = sum >> 4;              // 16次采样取平均(ADC码)
        ma = (uint32_t)tempadc * 50UL / 3UL;   // 换算为放电电流 mA
        if (ma > 65535UL) ma = 65535UL;        // USBCur为uint(16位)，防溢出
        stu_sysparm_info.USBCur = (uint)ma;    // 真实放电电流，单位 mA
        sum = 0;
        cnt = 0;
    } 



}


//-------------------输出电压检测-----------------------------
// 12位ADC，基准 4.096V，1 LSB = 1 mV（ADC脚上的电压，即分压中点电压）
// VOUT 经 10K/10K 分压，ADC采中点电压：VOUT(mV) = tempadc × (10000+10000)/10000 = tempadc × 2
void OutputVoltageDet(void)
{

    static xdata uchar cnt = 0;
    static xdata ulong sum = 0;
    xdata uint tempadc = 0;

    if (cnt < 2)
    {
        cnt++;
        sum += ADC_GetValue(ADCCH_VOUT, BASE_4096);
    }
    else
    {
        tempadc = sum >> 1;              // 2次采样取平均(分压中点电压,mV)
        stu_sysparm_info.OutputVoltage = (uint)((uint32_t)tempadc * 200 / 100);   // ×2 得到VOUT真实电压(mV)
        sum = 0;
        cnt = 0;

    } 


}


//-------------------电机电流检测-----------------------------
//void MotorCurrent_Check(void)   // 1ms周期调用
//{

//    static uchar  cnt = 0;
//    static ulong  sum = 0;      // 改为 32 位，防止溢出
//    uint  tempadc = 0;

//    if (cnt < 16)
//    {
//        cnt++;
//        sum += ADC_GetValue(ADCCH_MOTOR, ADC_REF_2048);
//    }
//    else
//    {
//        /*
//        980mA-->170-->5.76
//        */
//        tempadc = (uint)(sum >> 4);   // 除以 16，取平均
//        // stu_sysparm_info.MotorCur = (uint)((float)tempadc*5.76);
//        stu_sysparm_info.MotorCur = tempadc;
//        sum = 0;
//        cnt = 0;
//    }

//}



