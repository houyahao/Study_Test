
#include "Protect.h"


//-------------------错误检测-----------------------------
void ErrorCheck(void)  //10ms调用
{



    //充电过温  充电NC
    if(stu_sysparm_info.WorkMode >= MODE_CHARGE)
    {
        //0-45℃
        if((stu_sysparm_info.BatTemp > 45)||
            (stu_sysparm_info.BatTemp < 0))
        {
            if(stu_sysparm_info.BatTemp >= (-24))
            {
                if(stu_sysparm_info.ErrCode != ERROR_CHA_BAT_TEMP)
                {
                    stu_sysparm_info.ErrCode = ERROR_CHA_BAT_TEMP;
                } 
            }
        }
        else if((stu_sysparm_info.BatTemp >= 5)&&
                (stu_sysparm_info.BatTemp <= 40))
        {
            if(stu_sysparm_info.ErrCode == ERROR_CHA_BAT_TEMP)
            {
                SYS_USBDisENFlag = 0;    //开启放电
                stu_sysparm_info.ErrCode = ERROR_OFF;
            }
        }
    }
    //正常工作中电池过热，放电中电池高低温
	else if(stu_sysparm_info.WorkMode <= MODE_WORK)
    {
        if(stu_sysparm_info.BatTemp >= (-24)) //NTC没断开
        {
            if(SYS_DischargeFg == 1)
            {
                //放电温度保护
                if((stu_sysparm_info.BatTemp < (-20)) ||
                    (stu_sysparm_info.BatTemp > 55))
                {
                    if(stu_sysparm_info.ErrCode != ERROR_DIS_BAT_TEMP)
                    {
                        stu_sysparm_info.ErrCode = ERROR_DIS_BAT_TEMP;
                    }    
                }
            }
            else   //正常不放电电池高温
            {

                if((stu_sysparm_info.BatTemp >= (-15))&&
                    (stu_sysparm_info.BatTemp <= 50))
                {
                    if(stu_sysparm_info.ErrCode == ERROR_DIS_BAT_TEMP)
                    {
                        SYS_USBDisENFlag = 0;    //开启放电
                        stu_sysparm_info.ErrCode = ERROR_OFF;
                    }
                }

                if(stu_sysparm_info.BatTemp > 70)
                {
                    if(stu_sysparm_info.ErrCode != ERROR_BAT_OVERTEMP)
                    {
                        stu_sysparm_info.ErrCode = ERROR_BAT_OVERTEMP;
                    }
                }
                else if(stu_sysparm_info.BatTemp <= 45)
                {
                    if(stu_sysparm_info.ErrCode == ERROR_BAT_OVERTEMP)
                    {
                        SYS_USBDisENFlag = 0;    //开启放电
                        stu_sysparm_info.ErrCode = ERROR_OFF;
                    }
                }
            }

        }
    }
  
    //NTC断开
    if(stu_sysparm_info.BatTemp <= (-25))  //NTC断开
    {
        if(stu_sysparm_info.ErrCode != ERROR_BATNTC_OPEN)
        {
            stu_sysparm_info.ErrCode = ERROR_BATNTC_OPEN;
        }
    }
    else
    {
        if(stu_sysparm_info.ErrCode == ERROR_BATNTC_OPEN)
        {
            SYS_USBDisENFlag = 0;    //开启放电
            stu_sysparm_info.ErrCode = ERROR_OFF;
        }
    }




	//放电状态下检测过流
	if((SYS_DischargeFg == 1)&&(SYS_USBDisENFlag == 0))
	{
		static xdata uchar cnt = 0;

        if(stu_sysparm_info.OutputVoltage <= 1000)  //短路10ms
        {
            cnt = 0;
			SYS_USBDisENFlag = 1;
			stu_sysparm_info.WorkMode = MODE_SLEEP;
			stu_sysparm_info.LEDMode = LED_MODE_OFF;

			#if Uartdebug
			UartInit(UART_INIT_TX);
			uart_printf("\r\n");
			uart_printf("guoliuerr");
            uart_printf("VOUT=%d ",(int)stu_sysparm_info.OutputVoltage);
			UartInit(UART_INIT_RX);
			#endif 
        }


		// 放电过流500ms 短路10ms
		if(stu_sysparm_info.USBCur >= 2500)
		{
			if(++cnt >= 50) //500ms
			{
				cnt = 0;
				SYS_USBDisENFlag = 1;
				stu_sysparm_info.WorkMode = MODE_SLEEP;
				stu_sysparm_info.LEDMode = LED_MODE_OFF;

				#if Uartdebug
				UartInit(UART_INIT_TX);
				uart_printf("\r\n");
				uart_printf("guoliuerr");
				UartInit(UART_INIT_RX);
				#endif 
			}

		}
		else
		{
			cnt = 0;
		}

	}

}


//-------------------错误处理-----------------------------
void ErrorHandle(void)  //1ms调用
{
   
    if(stu_sysparm_info.ErrCode)
    {
        SYS_USBDisENFlag = 1;    //关闭放电
        SYS_ChargeFg = 0;  //关闭充电
    }

}

