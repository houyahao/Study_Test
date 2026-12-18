
#include "User.h"

Stu_SysParm_Info  stu_sysparm_info;

bit SYS_FirstPowerOnFg = 0; //首次上电标志

bit SYS_keyFg = 0;  // 中断唤醒按键  

bit SYS_USBDisENFlag = 0;  // USB放电 0:开启 1:关闭
bit SYS_DetectBatFg = 0; //锂电激活6S后检测电池电压标志  
bit SYS_DischargeFg = 0; //给其他设备充电  

 xdata uchar SYS_FirstPowerOnCnt = 0;  //首次上电计时

  xdata uchar SYS_FirstPowerOnCnt = 0;  //首次上电计时
  xdata uchar SYS_FirstPowerOnCnt = 0;  //首次上电计时
  xdata uchar SYS_FirstPowerOnCnt = 0;  //test1


//*****************充电参数****************
bit SYS_ChargeFg = 0;  // 充电开启关闭标志位
bit SYS_ChargeFastFg = 0;  // 充电快速调节标志
 xdata uchar SYS_ChargeFastCnt = 0;  //充电快速调节计时
xdata uchar dither_n   = 0;   // 整数部分
xdata uchar dither_m   = 0;   // 余数 0~9
xdata uchar dither_acc = 0;   // 误差累加器


//log 变量
 uint LOG_NUM_diff = 0;  //
 uint LOG_NUM_1000 = 0;  //


/* ==================== IO初始化 ==================== */
void IO_init(void)
{
    // /* ----- 端口 0 ----- */
    // P00_FUN_OUTPUT;          /* P00: 输出,接2位数码管驱动IC74HC595的数据输入SDI引脚 */
    // P01_FUN_OUTPUT;          /* P01: 输出,接2位数码管驱动IC74HC595的锁存LOAD引脚 */
    // P02_FUN_HR;            /* P02: UART升级引脚(平台配置) */
    // P03_FUN_AIN3;            /* P03: 输入电压检测,输入电压范围5V到28V,采样电阻47K和10K分压 */
    // P04_FUN_HR;              /* P04: NC,设置为高阻 */
    // P05_FUN_UP_INPUT;        /* P05: 前限位开关检测,低电平有效 */
    // P06_FUN_UP_INPUT;        /* P06: 后限位开关检测,低电平有效 */
    // P07_FUN_AIN7;            /* P07: 电机电流采样,采样电阻20mR */

    // /* ----- 端口 1 (电机H桥驱动 + 按键) ----- */
    // P10_FUN_HR;              /* P10: NC */
    // P11_FUN_UART;              /* P11: 芯片ISP烧录引脚,空着 */
    // P12_FUN_OUTPUT;          /* P12: 输出,有刷电机A端下管驱动,低电平关闭 */
    // P13_FUN_OUTPUT;          /* P13: 输出,有刷电机A端上管驱动,低电平关闭 */
    // P14_FUN_OUTPUT;          /* P14: 输出,有刷电机B端下管驱动,低电平关闭 */
    // P15_FUN_OUTPUT;          /* P15: 输出,有刷电机B端上管驱动,低电平关闭 */
    // P16_FUN_UP_INPUT;        /* P16: 上拉输入,取货按键 */
    // P17_FUN_UP_INPUT;        /* P17: 上拉输入,补货按键 */

    // /* ----- 端口 2 ----- */
    // P20_FUN_UP_INPUT;        /* P20: 激光反射感应引脚,高电平有物体遮挡 */
    // P21_FUN_OUTPUT;          /* P21: 输出,接2位数码管驱动IC74HC595的时钟输入SCLK引脚 */

    P0 = 0;                  /* 全部输出低电平,电机默认关闭 */
    P1 = 0;
    P2 = 0;

    /* ----- 端口 0 ----- */
    P00_FUN_AIN0;          /* P00: NTC_BAT,电池温度检测 */
    P01_FUN_UP_INPUT;          /* P01: 上拉输入,key,低电平有效 */
    P02_FUN_UP_UART;            /* P02: UART升级引脚(平台配置) */
    P03_FUN_AIN3;            /* P03: VBAT_DET,充满检测 */
    P04_FUN_AIN4;              /* P04: IUSB_DET,输出电流检测 */
    P05_FUN_AIN5;             /* P05: 插入检测 */
    P06_FUN_AIN6;        /* P06: VOUTA_DET,输出电压检测 */
    P07_FUN_HR;            /* P07: 空 */
		//P06_FUN_OUTPUT;
		//P07_FUN_OUTPUT;
    // P06_FUN_UP_INPUT;        /* P06: 后限位开关检测,低电平有效 */
    // P07_FUN_UP_INPUT;        /* P07: 后限位开关检测,低电平有效 */

    /* ----- 端口 1 (电机H桥驱动 + 按键) ----- */
    P10_FUN_UART;              /* P10: SDA */
    P11_FUN_OUTPUT;              /* P11: LED1 */
    P12_FUN_OUTPUT;              /* P12: LED2 */
    P13_FUN_PWM3;          /* P13: PWM 升压充电 */
    P14_FUN_OUTPUT;              /* P14: LED3 */
    P15_FUN_OUTPUT;              /* P15: LED4 */
    P16_FUN_OUTPUT;        /* P16: VOUT_EN */
    P17_FUN_OUTPUT;        /* P17: VSEN */

    /* ----- 端口 2 ----- */
    P20_FUN_OUTPUT;        /* P20: LIGHT */
    P21_FUN_AIN17;          /* P21: USBC_I 充电电流检测*/

    // P0 = 0;                  /* 全部输出低电平,电机默认关闭 */
    // P1 = 0;
    // P2 = 0;

    VSEN_ENABLE();
    VOUT_ENABLE();

}


/**********************************************************/
/**
	* @brief  EINT0初始化，P03、P02、P01，P00上升沿触发中断
  * @param  None
  * @retval None
	*/
void Enable_ExInt(void)
{
	P01_FUN_UP_INPUT;			//
	INT0_OPEN;							//外部中断0使能
	INT0_EDGE;							//外部中断0边沿触发
	/* 触发, P03~P00组 */
	IT0CON = LOW|P00_P03_M;		//中断源来自P03~P00组,上升沿触发
	INT_INT0;							//外部中断0中断使能
}

//
//关闭外部中断
// void Close_ExInt(void)
// {
	
// 	INT0 = 0;                        /* 关闭 INT0 中断使能 */
// }

/**
	* @brief  中断服务，External Interrupt 0
  * @param  None
  * @retval None
	*/
void isr_0() interrupt 0	
{
    // stu_sysparm_info.GotoSleepTime = 0;
	// KeyFlag_1=1;
	KeyFlag_1=1;
}


//-------------------休眠IO口配置-----------------------------
void IO_Sleep(void)
{
    P0 = 0;                  /* 全部输出低电平,电机默认关闭 */
    P1 = 0;
    P2 = 0;


    /* ----- 端口 0 ----- */
    P00_FUN_HR;          /* P00: NTC_BAT,电池温度检测 */
    P01_FUN_UP_INPUT;          /* P01: 上拉输入,key,低电平有效 */
    P02_FUN_HR;            /* P02: UART升级引脚(平台配置) */
    P03_FUN_HR;            /* P03: VBAT_DET,充满检测 */
    P04_FUN_HR;              /* P04: IUSB_DET,输出电流检测 */
    P05_FUN_AIN5;             /* P05: 插入检测 */
    P06_FUN_HR;        /* P06: VOUTA_DET,输出电压检测 */
    P07_FUN_HR;            /* P07: 空 */

    /* ----- 端口 1 (电机H桥驱动 + 按键) ----- */
    P10_FUN_HR;              /* P10: SDA */
    P11_FUN_OUTPUT;              /* P11: LED1 */
    P12_FUN_OUTPUT;              /* P12: LED2 */
    P13_FUN_HR;          /* P13: PWM 升压充电 */
    P14_FUN_OUTPUT;              /* P14: LED3 */
    P15_FUN_OUTPUT;              /* P15: LED4 */
    P16_FUN_OUTPUT;        /* P16: VOUT_EN */
    P17_FUN_OUTPUT;        /* P17: VSEN */

    /* ----- 端口 2 ----- */
    P20_FUN_HR;        /* P20: LIGHT */
    P21_FUN_HR;          /* P21: USBC_I 充电电流检测*/

    // P0 = 0;                  /* 全部输出低电平,电机默认关闭 */
    // P1 = 0;
    // P2 = 0;

    VSEN_DISABLE();
    VOUT_DISABLE();




}


// /*WKT_LRC定时函数*/
// void WKT_LRC_ms(unsigned int i)
// {
// 	WKTCON = WKTCON&0xFC;
// 	WKTCON |= ((i-1)&0x03);
// 	WKTSS = (i-1)>>2;
// }

// void WKT_INIT(void)
// {
// 	WKT_LRC_OPEN;					//WDT使能，时钟为LRC
// 	WKT_LRC_ms(500);			//WKT计时500ms
// 	INT_WKT;							//WKT中断使能

// }

// /**
// 	* @brief  wkt中断服务
//   * @param  None
//   * @retval None
// 	*/
// void wkt_isr() interrupt 5
// {
// 	if(WKTCON & 0x10)
// 	{
// 		WKTCON &= 0xEF;	//清WKT中断标志

// 	}
// }

/**
	* @brief  延时函数，24M系统时钟.
  * @param  n:延时时间，单位us
  * @retval None
	*/
void delay_us(int n)
{
	int i, j;
	
	for(i=0; i<n; i++)
	{
		for(j=0; j<4; ++j);
	}
}


//-------------------系统休眠-----------------------------
void Box_Sleep(void)
{
    static uint ChargeADCNum = 0;
    uchar i;
	WDT_CLOSE;//关闭看门狗
	PWMEN=0;
	TR0=0;
	TR1=0;
	LSCON=0;
//		/* 睡眠前先关显示再拉低 RES 脚: 1) 避免 VDD 掉电时屏内电荷未放完,
//	   唤醒瞬间花屏; 2) 睡眠期间 SDA/SCL 被干扰后靠 RES 复位屏, 避免再出"竖条" */
//	OLED_DisPlay_Off();
//	OLED_RES_Clr();
	Delay_ms(5);
	IO_Sleep();	//休眠IO处理
	CLOSE_IIC;								//关闭IIC
    CLOSE_POR;								//关闭POR复位
    CLOSE_LVD;								//关闭LVD
	CLOSE_TK;									//关闭TK
	FSCMD = 0x00;							//CMD清0
	FLASH_SLEEP;							//Flash进入休眠模式
	// ADC_VDD;									//ADC选择VDD基准	
	// LDO_MODE3;								//LDO模式选择，低功耗下抗干扰能力逐渐增强，VDD=3.3V
	// 													//模式0：3.1uA
	// 													//模式1：4.1uA
	// 													//模式2：4.6uA，
	// 													//模式3：5.7uA
														
	// SLEEP_STOP;								//进入STOP模式
	// _nop_();
	// _nop_();
	// _nop_();

    while(1)
    {

		ADC_VDD;									//ADC选择VDD基准	
		WDT_INT_1000MS;                 /* 看门狗 31ms 中断，不复位 */
		WDT_OPEN;                       /* 喂狗 */
		// EA = 1;                         /* 开总中断 */
		
        i = PWCON;	
        PWCON |= 0x38;    	
        delay_us(5);							//延时5us等待LDO稳定
        LDO_MODE0;								//LDO模式选择，低功耗下抗干扰能力逐渐增强，VDD=3.3V
                                                            //模式0：4.5uA
                                                            //模式1：5.2uA
        delay_us(5);							//延时5us等待LDO稳定															
        SLEEP_STOP;								//进入STOP模式
        _nop_();
        _nop_();
        _nop_();
        PWCON = i;    
        
        // LDO_MODE0;								//LDO模式选择，低功耗下抗干扰能力逐渐增强，VDD=3.3V
		// 										//模式0：3.1uA
		// 										//模式1：4.1uA
		// 										//模式2：4.6uA，
		// 										//模式3：5.7uA
												
		// SLEEP_STOP;								//进入STOP模式
		//?		WDT_OPEN; //判断按键是否打开		WDT_OPEN; 
		P05_FUN_AIN5;		
        ChargeADCNum = ADC_GetValue(ADCCH_VIN, BASE_4096);

        // #if Uartdebug
        // UartInit(UART_INIT_TX);
        // uart_printf("\r\n");
        // uart_printf("sleep");
        // UartInit(UART_INIT_RX);
        // #endif
  

        if(ChargeADCNum >= 1000)
        {
            stu_sysparm_info.GotoSleepTime = 0;  
			// stu_sysparm_info.WorkMode = MODE_CHARGE;

            #if Uartdebug
            UartInit(UART_INIT_TX);
            uart_printf("\r\n");
            uart_printf("ChargeADCNum= %d, break", ChargeADCNum);
            UartInit(UART_INIT_RX);
            #endif

            break;
        }

        if(P01 == 0)
        {
            stu_sysparm_info.GotoSleepTime = 0;
            SYS_keyFg = 1;
            #if Uartdebug
            UartInit(UART_INIT_TX);
            uart_printf("\r\n");
            uart_printf("KeyFlag_1 break");
            UartInit(UART_INIT_RX);
            #endif

            break;
        }


    }

    WDT_INT_1000MS;                  /* 看门狗初始化1000ms */
    WDT_OPEN;
    // Close_ExInt();			

    IO_init();
Delay_ms(20);
//    OLED_Init();
//	  Delay_ms(20);
//	OLED_ColorTurn(0);//0正常显示，1 反色显示
//    OLED_DisplayTurn(0);//0正常显示 1 屏幕翻转显示
//    // OLED_Clear();   // 清屏
//		// 	RefreshLens();
//		// OLED_Refresh();

    Timer0Init();                    /* 系统时基 */
    Timer1Init();                    /* 恢复Timer1: 充电PWM快速调节(休眠时TR1被清零) */
    UartInit(UART_INIT_RX);                      /* 串口升级接收 */
    ChargeInit();                    /* 恢复充电PWM输出(休眠时PWMEN被清零, 否则唤醒后无PWM无充电电流) */
    Enable_ExInt();
    if(SYS_keyFg)
    {
        SYS_keyFg = 0;
        ShortKeyFlag_1 = 1; //低功耗唤醒识别到短按，松开不检测短按，只能检测一次短按
        /* 唤醒时按键还按着: 锁住按键检测, 松手不再产生短按/长按事件 */
        if(KEY_STATE_1 == RESET)
        {
            KeyWakeLock_1 = 1;
        }
    }

}



/* ==================== 系统任务调度 ====================
* 功能: 基于时基标志调度各周期任务
*   1ms:  喂狗/电流采样/串口接收超时
*   10ms: 按键扫描/过流保护/状态机
*   100ms:阶段超时检测/串口升级命令检测
*   200ms:显示闪烁处理
*=========================================================*/
void SystemTaskRun(void)
{
    /* ----- 1ms任务 ----- */
    if(SystemTimeFlag_1ms)
    {
		static uchar ChargeAdjustCnt = 0;

        SystemTimeFlag_1ms = 0;
        WDT_OPEN;                              /* 喂看门狗 */
        // IsenseAdcDet();                        /* 电机电流采样 */
        /* 串口接收超时清零(超过10ms无后续数据视为一帧结束) */
        if(UartTimeOutCnt1 < 10) UartTimeOutCnt1++;
        else { UartTimeOutCnt1 = 15; UartRevCnt1 = 0; }
        // MotorCurrent_Check();
        ErrorHandle();

        KeyEvent_Handle();      // 按键处理

        Charge_CurrentDet();     // 充电电流检测


		//-------------------充电闭环控制-----------------------------//
		if(SYS_ChargeFg)  //开启充电
		{
			if(SYS_ChargeFastFg == 1) //快速调节
			{
				ChargeControl();                             //充电电流PI闭环调节
			}
			else	//慢速调节
			{
				ChargeAdjustCnt++;
				if(ChargeAdjustCnt >= 20) //20ms调节一次
				{
					ChargeAdjustCnt = 0;
					ChargeControl();                             //充电电流PI闭环调节
                    ChargeRun(stu_sysparm_info.ChargeValue / 10);
				}
			}
		}
		else
		{
            SYS_ChargeFastFg = 0;  //关闭充电快速调节
            SYS_ChargeFastCnt = 0;
			stu_sysparm_info.ChargeValue = 0;                //未充电时占空比清零
            ChargeRun(0);
		}

		//-------------------PWM抖动参数计算-----------------------------//
		// 将 ChargeValue 分解为 dither_n（商）和 dither_m（余数）
		// 用于硬件PWM的抖动插值，提高等效分辨率
		dither_n = stu_sysparm_info.ChargeValue / 10;
		dither_m = stu_sysparm_info.ChargeValue % 10;



    }

    
    /* ----- 10ms任务 ----- */
    if(SystemTimeFlag_10ms)
    {
        SystemTimeFlag_10ms = 0;

        ChargeState_Det();
		BATVoltage_Check();			//电池水平检测
		USB_CurrentDet();			//USB电流检测
		BATNtcDet();				//电池温度检测
		OutputVoltageDet();			//输出电压检测
        ErrorCheck();

		if((stu_sysparm_info.WorkMode <= MODE_WORK)&&
			(SYS_FirstPowerOnFg == 0))
        {
            KeyJudge_1();    // 按键判断
        }

        LEDShow_Handle();    // 灯关处理

    }



    /* ----- 100ms任务 ----- */
    if(SystemTimeFlag_100ms)
    {
        SystemTimeFlag_100ms = 0;

        /* 串口升级命令检测:AA 55 .. 93 -> 软件复位进Bootloader */
        if((UartRevReset[0] == 0xAA) && (UartRevReset[1] == 0x55))
        {
            if(UartRevReset[3] == 0x93)
            {
                IAR_Soft_Rst_Option();
            }
        }

        if(SYS_FirstPowerOnFg == 1)
        {
            LED1_OPEN;
            LED2_OPEN;
            LED3_OPEN;
            LED4_OPEN;    
        }
        else
        {
            ScreenShow_Content();    // 显示内容
        }


        SysModeRun();            // 状态统运行运行
//         MotorControl();        // 电机控制

// //-------------------电池电量检测-----------------------------
        if((SYS_FirstPowerOnFg == 0)||
            (SYS_DetectBatFg == 1))
		{
			BAT_SOCCalculate();			//电池电量计算
		}

    }



    if(SystemTimeFlag_200ms)
    {
        static uchar testcnt=0;
        SystemTimeFlag_200ms = 0;


			testcnt++;
			if(testcnt>5)
			{
				testcnt=0;

				//调试心跳:每1.2s打印 S=状态 E=故障码 C=剩余数量 F=前限位 R=后限位 K1=取货键 K2=补货键 L=激光(原始电平)
				//注:KeyEvent在10ms状态机中被即时消费清零,200ms采样恒为0,打印按键引脚原始电平更直观
				#if Uartdebug
				UartInit(UART_INIT_TX);
                uart_printf("\r\n");
                uart_printf("M=%d ",(uint)stu_sysparm_info.WorkMode);
                uart_printf("E=%d ",(uint)stu_sysparm_info.ErrCode);

                // uart_printf("ChargeDetNum=%d ",(uint)stu_sysparm_info.ChargeDetNum);
                // uart_printf("B_1000=%d ",(uint)stu_sysparm_info.BatLevel_1000);
                // uart_printf("B_L=%d ",(uint)stu_sysparm_info.BatLevel);
                // uart_printf("B_V=%d ",(uint)stu_sysparm_info.BatVoltage);
                // uart_printf("C_Cur=%d ",(uint)stu_sysparm_info.ChargeCur);
                // uart_printf("C_Value=%d ",(uint)stu_sysparm_info.ChargeValue);
                // uart_printf("C_DetNum=%d ",(uint)stu_sysparm_info.ChargeDetNum);
                // uart_printf("USBCur=%d ",(uint)stu_sysparm_info.USBCur);
                // uart_printf("VOUT=%d ",(uint)stu_sysparm_info.OutputVoltage);
                // uart_printf("B_Temp=%d ",(uint)stu_sysparm_info.BatTemp);
                // uart_printf("ErrCnt=%d ",(uint)stu_sysparm_info.ErrCnt);
                // uart_printf("SysRunTimeCnt=%d ",(uint)stu_sysparm_info.SysRunTimeCnt);
                // uart_printf("ChargeFg=%d ",(uint)SYS_ChargeFg);
                // uart_printf("ChargeFastFg=%d ",(uint)SYS_ChargeFastFg);
                // uart_printf("ChargeFastCnt=%d ",(uint)SYS_ChargeFastCnt);
                // uart_printf("USBEN_Fg=%d ",(uint)SYS_USBDisENFlag);
                // uart_printf("Dis_Fg=%d ",(uint)SYS_DischargeFg);
                // uart_printf("diff=%d ",(uint)LOG_NUM_diff);
                // uart_printf("T_1000=%d ",(uint)LOG_NUM_1000);

//                uart_printf("LongKeyProFlag_1=%d ",(uint)LongKeyProFlag_1);
                // uart_printf("SysTime=%d ",(uint)stu_sysparm_info.SysTime);
                // uart_printf("SYS_RefreshScreenFg=%d ",(uint)SYS_RefreshScreenFg);
                // uart_printf("LowPowerTime=%d ",(uint)stu_sysparm_info.LowPowerTime);
                // if(P00 == 0)
                // {
                //     uart_printf("P00=0");
                // }
                // else
                // {
                //     uart_printf("P00=1");
                // }

                // if(P01 == 0)
                // {
                //     uart_printf("P01=0");
                // }
                // else
                // {
                //     uart_printf("P01=1");
                // }

                // if(P02 == 0)
                // {
                //     uart_printf("P02=0");
                // }
                // else
                // {
                //     uart_printf("P02=1");
                // }

                // if(P03 == 0)
                // {
                //     uart_printf("P03=0");
                // }
                // else
                // {
                //     uart_printf("P03=1");
                // }


				UartInit(UART_INIT_RX);

				#endif
			}

    }


}



//-------------------系统休眠-----------------------------
void SysModeRun(void)   //100ms周期调用
{

    static uchar ChargeDetCnt = 0;  /* charge-detect confirm counter */

	//首次上电
	if (SYS_FirstPowerOnFg == 1)
	{
		SYS_FirstPowerOnCnt++;

		if(SYS_FirstPowerOnCnt >= 70)
		{
			SYS_DetectBatFg = 1;
		}

		//10s后同步真实电量
		if (SYS_FirstPowerOnCnt >= 90)//9s
		{
			SYS_FirstPowerOnCnt = 0;
			SYS_FirstPowerOnFg = 0;
		}
		
	}

    /* Confirm the charger for 3 consecutive samples (300ms): a single noisy
       VIN reading must not flip us into MODE_CHARGE, because ScreenShow_Charge
       paints bat1_2408 (the 3-pixel fill bar) inside the low-battery blink. */
    if((stu_sysparm_info.ChargeDetNum >= BAT_CHARGE_DET_NUM)&&(SYS_FirstPowerOnFg == 0))
    {
        if(ChargeDetCnt < 3) ChargeDetCnt++;
    }
    else
    {
        ChargeDetCnt = 0;
    }

    if((ChargeDetCnt >= 3)&&(stu_sysparm_info.ChargeDetNum >= BAT_CHARGE_DET_NUM))
    {
        
        SYS_USBDisENFlag = 1;

        //
        if(stu_sysparm_info.BatLevel_1000 >= 1000)
        {
            stu_sysparm_info.LEDMode = LED_MODE_OFF;
            stu_sysparm_info.WorkMode = MODE_CHAFULL;

            // #if Uartdebug
            // UartInit(UART_INIT_TX);
            // uart_printf("\r\n");
            // uart_printf("MODE_CHAFULL");
            // UartInit(UART_INIT_RX);
            // #endif
        }
        else if((stu_sysparm_info.BatLevel_1000 < 1000)&&
                (stu_sysparm_info.ChargeToFullFg == 0))
        {
            stu_sysparm_info.ChargeToFullFg = 1;
            SYS_ChargeFastFg = 0;
            SYS_ChargeFastCnt = 0;
            stu_sysparm_info.ChargeValue = 0;
            stu_sysparm_info.LEDMode = LED_MODE_OFF;
            stu_sysparm_info.WorkMode = MODE_CHARGE;

            #if Uartdebug
            UartInit(UART_INIT_TX);
            uart_printf("\r\n");
            uart_printf("MODE_CHARGE");
            UartInit(UART_INIT_RX);
            #endif
        }

        


		
   
    }
    else if(stu_sysparm_info.ChargeDetNum < BAT_CHARGE_DET_NUM) //拔掉充电器
    {
        if(stu_sysparm_info.WorkMode >= MODE_CHARGE)
		{
			stu_sysparm_info.ChargeToFullFg = 0;
            SYS_ChargeFg = 0;  //关闭充电

            if(stu_sysparm_info.ErrCode == ERROR_CHA_BAT_TEMP)
            {
                stu_sysparm_info.ErrCode = ERROR_OFF;
            }

			stu_sysparm_info.WorkMode = MODE_SLEEP; //
		}
    }

    /* 低电关机计时清零: 只要不是持续低电就复位,
       覆盖工作/充电/满电所有分支, 避免残留计数,
       否则从低电恢复后下一次低电会立刻关机
       (低电闪烁显示见 ScreenShow_Content). */
    // stu_sysparm_info.LowPowerTime = 0;

    // //首次上电长按1S开机
    // if(SYS_FirstPowerFg)
    // {
    //     stu_sysparm_info.LongKeyTime = 100;
    // }
    // else     //上电长按5S开机
    // {
    //     if(stu_sysparm_info.WorkMode == MODE_OFF)
    //     {
    //         stu_sysparm_info.LongKeyTime = 100;
    //     }
    //     else
    //     {
    //         stu_sysparm_info.LongKeyTime = 300;
    //     }
    // }


	//充电调节
	if(SYS_ChargeFastFg == 0)
	{
		SYS_ChargeFastCnt++;
		if(SYS_ChargeFastCnt >= 50) //5s进入快速调节
		{
			SYS_ChargeFastCnt = 0;
			SYS_ChargeFastFg = 1;
		}
	}
	else
	{
		SYS_ChargeFastCnt = 0;
	}



    if(stu_sysparm_info.WorkMode >= MODE_WORK)
    {
        stu_sysparm_info.GotoSleepTime = 0;
    }


	//放电检测  ，工作模式监测
	if((SYS_USBDisENFlag == 0)&&(stu_sysparm_info.WorkMode == MODE_WORK))
	{
        VOUT_ENABLE();          
        if((stu_sysparm_info.USBCur >= 48)&&
            (stu_sysparm_info.BatLevel >= BAT_LEVEL_ONE))
        {
            if(stu_sysparm_info.WorkMode <= MODE_WORK)
            {
                SYS_DischargeFg = 1;
                stu_sysparm_info.SysRunTimeCnt = 0;
            }
        }
        else if(stu_sysparm_info.USBCur == 0)
        {
            SYS_DischargeFg = 0;
        }
	}
    else
    {
        VOUT_DISABLE();          
	    SYS_DischargeFg = 0;
    }


    if(stu_sysparm_info.ErrCode == ERROR_OFF)
    {
        stu_sysparm_info.ErrCnt = 0;
    }

    if(stu_sysparm_info.WorkMode != MODE_WORK)
    {
        stu_sysparm_info.LowPowerTime = 0;
    }

    switch(stu_sysparm_info.WorkMode)
    {
        case MODE_SLEEP:
			if((SYS_FirstPowerOnFg == 0)&&(KEY_STATE_1 == SET))
			{
				stu_sysparm_info.GotoSleepTime++;
			}	
			else
			{
				stu_sysparm_info.GotoSleepTime = 0;
			}

            if(stu_sysparm_info.GotoSleepTime >= 50) //5S
            {
                stu_sysparm_info.GotoSleepTime = 0;
                Box_Sleep();
            }

            break;

        case MODE_WORK:
            //无操作 30S关机 
            if((SYS_DischargeFg == 0)&&
                (stu_sysparm_info.LEDMode == LED_MODE_OFF))
            {
                stu_sysparm_info.SysRunTimeCnt++;
                if(stu_sysparm_info.SysRunTimeCnt >= 300) //30S
                {
                    stu_sysparm_info.SysRunTimeCnt = 0;
                    stu_sysparm_info.WorkMode = MODE_SLEEP; //
                }
            }
            else
            {
                stu_sysparm_info.SysRunTimeCnt = 0;
            }

            if((stu_sysparm_info.ErrCode != ERROR_OFF)&&
                (stu_sysparm_info.ErrCode != ERROR_CHA_BAT_TEMP))
            {
                stu_sysparm_info.ErrCnt++;
                if(stu_sysparm_info.ErrCnt >= 50) //5S
                {
                    stu_sysparm_info.ErrCnt = 0;
                    stu_sysparm_info.WorkMode = MODE_SLEEP; //
                }
            }

            if(stu_sysparm_info.BatLevel == BAT_LEVEL_ZERO)
            {
                stu_sysparm_info.LowPowerTime++;
                if(stu_sysparm_info.LowPowerTime >= 50) //5S
                {
                    stu_sysparm_info.LowPowerTime = 0;
                    stu_sysparm_info.WorkMode = MODE_SLEEP; //
                }
            }
            else
            {
                stu_sysparm_info.LowPowerTime = 0;
            }

            break;


        case MODE_CHARGE:
            stu_sysparm_info.ErrCnt = 0;
			if(stu_sysparm_info.ErrCode == ERROR_OFF)
			{
				SYS_ChargeFg = 1;  //开启充电					
			}	

            break;

        case MODE_CHAFULL:
            stu_sysparm_info.ErrCnt = 0;
			if(stu_sysparm_info.BatLevel_1000 == 1000)
			{
				if(stu_sysparm_info.BatVoltage >= 16500)
				{
					SYS_ChargeFg = 0;  //关闭充电
				}
				else
				{
					SYS_ChargeFg = 1;  //开启充电
				}
			}
            break;

        default:
            break;
    }

}



// 电压表（4串总电压，单位：mV，对应 0%~100% 电量，每格 10%）
// 首点 12600、末点 16600 保持不变
// 根据实测 5V/2A 放电数据优化：
// 16.587V@4格，15.315V@3格，14.596V@2格，14.208V@1格，12.208V@0格记录
// 目标：4格/3格/2格/1格切换时间尽量均匀
code uint16_t volt_table[11] = {
    12900,  // 0%   (单节 3.150V)  保持不变
    13855,  // 10%  (单节 3.463V)
    14222,  // 20%  (单节 3.556V)
    14378,  // 30%  (单节 3.595V)
    14534,  // 40%  (单节 3.634V)
    14775,  // 50%  (单节 3.694V)
    15070,  // 60%  (单节 3.768V)
    15384,  // 70%  (单节 3.846V)
    15785,  // 80%  (单节 3.946V)
    16186,  // 90%  (单节 4.047V)
    16600   // 100% (单节 4.150V)  保持不变
};



// 输入：电池电压，单位 mV
// 输出：电量百分比 0~1000（即 0.0% ~ 100.0%，分辨率 0.1%）
static uint16_t GetBatteryPercent(uint16_t voltage_mV)
{
    uint8_t i;

    if (voltage_mV <= volt_table[0])   return 0;      // 最低点返回 0
    if (voltage_mV >= volt_table[10])  return 1000;   // 最高点返回 1000

    for (i = 0; i < 10; i++)
    {
        if (voltage_mV < volt_table[i + 1])
        {
            // 落在 volt_table[i] ~ volt_table[i+1] 之间
            // 百分比 = i*100 + (voltage - low) * 100 / (high - low)
            uint16_t pct = (uint16_t)(i * 100 +
                           (uint32_t)(voltage_mV - volt_table[i]) * 100 /
                           (volt_table[i + 1] - volt_table[i]));

            return pct ? pct : 1;   // 大于最低点至少返回 1（即 0.1%）
        }
    }

    return 1000; // 理论上不会执行到这里
}



/*============================================================================
 * 电池电量计算 (SOC)
 * 调用周期：100ms
 * 说明：
 *   1. 根据电池电压查表得到参考电量，再通过节流逻辑平滑跟踪。
 *   2. 放电只降不升，充电只升不降。
 *   3. 充电模式不限制 99%，充满判断由其他位置处理。
 *============================================================================*/


/*---------------------------- 函数实现 ------------------------------------*/
void BAT_SOCCalculate(void)  // 每 100ms 调用一次
{
	static bit            emergency_start_fg = 0;         // 应急启动标志
	static uchar          emergency_start_cnt = 0;         // 应急启动计数器

	static xdata uint16_t    TempBatlevel_1000 = 0;   // 由电压查表得到的参考电量 0~1000
    // static xdata uint16_t dis_tick = 0;           // 放电节流计数器（100ms）
    // static xdata uint16_t chg_tick = 0;           // 充电节流计数器（100ms）

    int  diff = 0;                                // 电量差值，初始化为 0
    // uint DynamicVoltage = 0;                      // 补偿电压，单位 mV
    uint tempBatVoltage = 0;                      // 补偿后的电池电压，不直接修改全局变量

    TempBatlevel_1000 = GetBatteryPercent(stu_sysparm_info.BatVoltage);

    /*==================== 放电模式：电机放电 或 5V2A 放电 ====================*/
    if (stu_sysparm_info.WorkMode <= MODE_WORK)
    {
        // // 根据放电类型选择补偿电压
        // if (Motor_Duty)                           // 电机启动，大电流优先补偿
        // {
        //     DynamicVoltage = BAT_COMP_MOTOR_DISCHARGE;
        // }
        // else if (SYS_DischargeFg == 0)            // 无放电
        // {
        //     DynamicVoltage = BAT_COMP_NO_DISCHARGE;
        // }
        // else                                      // 5V 2A 放电
        // {
        //     DynamicVoltage = BAT_COMP_5V2A_DISCHARGE;
        // }

        // 计算补偿后的电压，用临时变量，避免反复修改全局电压导致漂移
        // tempBatVoltage = stu_sysparm_info.BatVoltage + DynamicVoltage;
        // TempBatlevel_100 = GetBatteryPercent(tempBatVoltage);

        if (stu_sysparm_info.BatVoltage)          // 电压有效才处理
        {
            // 首次上电，直接同步真实电量
            if (SYS_FirstPowerOnFg == 1)
            {
                stu_sysparm_info.BatLevel_1000 = TempBatlevel_1000;
                stu_sysparm_info.dis_tick = 0;
                stu_sysparm_info.chg_tick = 0;

				#if Uartdebug
				UartInit(UART_INIT_TX);
				uart_printf("\r\n");
				uart_printf("TempBatlevel_1000=%d ",(int)TempBatlevel_1000);
				uart_printf("BatLevel_1000=%d ",(int)stu_sysparm_info.BatLevel_1000);
				UartInit(UART_INIT_RX);
				#endif 

            }
            else  // 非首次上电，根据电量差值判断是否需要同步
            {

                if (stu_sysparm_info.BatVoltage <= 12900) //检测是否为应急启动
                {
					if(emergency_start_fg == 0)
					{
						emergency_start_fg = 1;
					}
                }

				if(emergency_start_fg == 1)
				{
					emergency_start_cnt++;
					if(emergency_start_cnt >= 30)
					{
						emergency_start_fg = 0;
						emergency_start_cnt = 0;
						stu_sysparm_info.dis_tick = 0;

						if (stu_sysparm_info.BatVoltage <= 12900) //电池低电
						{
                            stu_sysparm_info.BatLevel_1000 = 0;     // 不足 1% 直接清 0

                            // if(stu_sysparm_info.BatLevel_1000 >= 10)
                            // {
                            //     stu_sysparm_info.BatLevel_1000 -= 10;   // 每次减 1%
                            // }
                            // else
                            // {
                            //     stu_sysparm_info.BatLevel_1000 = 0;     // 不足 1% 直接清 0
                            // }
						}
						else   //不为应急启动
						{
                            stu_sysparm_info.BatLevel_1000 = TempBatlevel_1000;
						}
					}
				}

                // 放电只降不升
                if (TempBatlevel_1000 < stu_sysparm_info.BatLevel_1000)
                {
                    diff = stu_sysparm_info.BatLevel_1000 - TempBatlevel_1000;

                    if (stu_sysparm_info.BatVoltage > 12900) //
                    {
                        stu_sysparm_info.dis_tick++;

                        if (diff > 500)  
                        {
                            stu_sysparm_info.BatLevel_1000 = TempBatlevel_1000;
                        }
                        else
                        {
                            // 5V2A 放电：约 19.0s 更新 0.1%
                            stu_sysparm_info.need_tick = 190;  // 190s，5V2A 放电 1% 所需时间（4000mAh = 119×1.6）
                        }

						if (stu_sysparm_info.dis_tick >= stu_sysparm_info.need_tick)
						{
							if(stu_sysparm_info.BatLevel_1000 > 0)
							{
								stu_sysparm_info.BatLevel_1000--;
							}
							stu_sysparm_info.dis_tick = 0;
						}
                    }
                }
                else
                {
                    stu_sysparm_info.dis_tick = 0;
                }
            }
        }
    }
    /*============================ 充电模式 ============================*/
    else if (stu_sysparm_info.WorkMode == MODE_CHARGE)
    {
        // // 根据充电电流选择补偿电压
        // if (stu_sysparm_info.ChargeCur >= 10)     // 1A 或 2A 充电
        // {
        //     DynamicVoltage = BAT_COMP_CHARGE_1A2A;
        // }
        // else                                      // 涓流 500mA
        // {
        //     DynamicVoltage = BAT_COMP_CHARGE_TRICKLE;
        // }

        // 计算补偿后的电压，用临时变量，避免反复修改全局电压导致漂移
        // tempBatVoltage = stu_sysparm_info.BatVoltage - DynamicVoltage;
        // TempBatlevel_100 = GetBatteryPercent(tempBatVoltage);
        if (stu_sysparm_info.BatVoltage >= 16750)
        {
            TempBatlevel_1000 = 1000;
            stu_sysparm_info.BatLevel_1000 = 1000;
            stu_sysparm_info.chg_tick = 0;
        }

		
        // 充电只升不降（不限制 99%，充满判断由其他位置处理）
        if (TempBatlevel_1000 > stu_sysparm_info.BatLevel_1000)
        {
            diff = TempBatlevel_1000 - stu_sysparm_info.BatLevel_1000;

        	if (stu_sysparm_info.BatVoltage < 16750)
            {
                stu_sysparm_info.chg_tick++;

                if (diff >= 400)
                {
                    stu_sysparm_info.BatLevel_1000 = TempBatlevel_1000; //充电激活
                }
                else if(diff > 250)
				{
                    // 差值 > 250，固定 10S 更新
                    stu_sysparm_info.need_tick = 10; //1s更新0.1%
				}
                else if(diff <= 250)
                {
					/*
					| 阶段           | 电量区间     | 0.1% 格数 | 充电电流   | 等效功率 | 每 0.1% 时间 | 每 1% 时间 | 阶段总时间           |
					| :------------- | :----------- | :-------- | :--------- | :------- | :----------- | :--------- | :------------------- |
					| 恒流快充       | 0%～98.4%    | 984       | 5V×3.0A    | 10.72 W  | **19.9 S**   | **199 S**  | **19582 S (5h26m)**  |
					| 降流段（平均） | 98.4%～99.8% | 14        | 5V×1.7A    | 2.70 W   | **78.9 S**   | **789 S**  | **1105 S (18.4m)**   |
					| 涓流           | 99.8%～100%  | 2         | 5V×0.4A    | 1.70 W   | **125.4 S**  | **1254 S** | **251 S (4.2m)**     |
					| **合计**       | **0%～100%** | **1000**  | —          | —        | **20.94 S**  | **209.4 S**| **20937 S (5h49m)**  |

					说明（5V3A 输入，电池 4000mAh / 4 串，标称 14.8V，总能量 59.2Wh，0.1% 对应 0.0592Wh）：
					1. 以 5V2A 实测数据（4000mAh 折算）为基准：恒流 1.9A 时 0.1%→31.4s；
					   降流段平均 1.15A（1.9A→0.4A）时 0.1%→116.6s；涓流 0.4A 时 0.1%→125.4s。
					2. 改为 5V3A：恒流 3A → 31.4×1.9/3 ≈ 19.9s（need_tick=199）；
					   降流段 3A→0.4A，平均 1.7A → 116.6×1.15/1.7 ≈ 78.9s（need_tick=789）；
					   涓流仍为 0.4A → 125.4s（need_tick=1254）不变。
					*/
					if (stu_sysparm_info.BatLevel_1000 < 984)
					{
						// 0%～98.4% 恒流快充 5V×3A，0.1%→19.9s
						stu_sysparm_info.need_tick = 199;
					}
					else if (stu_sysparm_info.BatLevel_1000 < 998)
					{
						// 98.4%～99.8% 降流段 3A→0.4A（平均 1.7A），0.1%→78.9s
						stu_sysparm_info.need_tick = 789;
					}
					else
					{
						// 99.8%～100% 涓流 0.4A，0.1%→125.4s（不变）
						stu_sysparm_info.need_tick = 1254;
					}

                }

                if (stu_sysparm_info.chg_tick >= stu_sysparm_info.need_tick)
                {
                    stu_sysparm_info.BatLevel_1000++;
                    if(stu_sysparm_info.BatLevel_1000 > 1000)
                    {
                        stu_sysparm_info.BatLevel_1000 = 1000;        
                    }
                    stu_sysparm_info.chg_tick = 0;
                }
            }
        }
        else
        {
            stu_sysparm_info.chg_tick = 0;
        }

    }

    LOG_NUM_diff = diff;   // 调试用，记录本次差值
    LOG_NUM_1000 = TempBatlevel_1000; // 调试用，记录本次电量等级

    /*==================== 电量等级判断 ====================*/
    if (stu_sysparm_info.BatLevel_1000 <= 0)
    {
        stu_sysparm_info.BatLevel = BAT_LEVEL_ZERO;
    }
    else if (stu_sysparm_info.BatLevel_1000 <= 250)
    {
        stu_sysparm_info.BatLevel = BAT_LEVEL_ONE;
    }
    else if (stu_sysparm_info.BatLevel_1000 <= 500)
    {
        stu_sysparm_info.BatLevel = BAT_LEVEL_TWO;
    }
    else if (stu_sysparm_info.BatLevel_1000 <= 750)
    {
        stu_sysparm_info.BatLevel = BAT_LEVEL_THREE;
    }
    else
    {
        stu_sysparm_info.BatLevel = BAT_LEVEL_FOUR;
    }

}






//-------------------系统参数初始化-----------------------------
void SysData_Init(void)
{
    stu_sysparm_info.WorkMode = MODE_SLEEP;
    stu_sysparm_info.BatLevel_1000 = 1000;
    stu_sysparm_info.BatLevel = BAT_LEVEL_THREE;
	SYS_FirstPowerOnFg = 1;
    // SYS_RefreshScreenFg = 1;
	stu_sysparm_info.SysRunTimeCnt = 0;
    stu_sysparm_info.ChargeToFullFg = 0;
    stu_sysparm_info.ChargeDetNum = 0;
    // stu_sysparm_info.LongKeyTime = 150;
	SYS_ChargeFastFg = 0;
	SYS_ChargeFastCnt = 0;  //重置充电快速调节计数
    SYS_USBDisENFlag = 1;

}


