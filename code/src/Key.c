
#include "Key.h"




bit KeyFlag_1 = 0;  //启动按键检测
static  bit JugeKeyStateFlag_1 = 0;	//消抖结束-->判断按键状态
static xdata uint8_t RemoveKey10ms_1 = 0;		//按键消抖检测时间
static  bit LongKeyProFlag_1 = 0;	//防止重复检测
static xdata uint16_t KeyCount10ms_1 = 0;		//按键计时

bit ShortKeyFlag_1 = 0;
bit LongKeyFlag_1 = 0;
bit KeyWakeLock_1 = 0;   //低功耗唤醒锁: 唤醒时按键仍按着,锁住按键检测,松手不产生短按/长按




/* 按键判断 */
void KeyJudge_1(void)
{
	/* 低功耗唤醒锁: 唤醒时按键还按着, 锁住按键检测;
	   等待按键松开后自动解锁, 并清掉本次按/松留下的全部状态,
	   松手不再产生短按/长按事件 */
	if(KeyWakeLock_1)
	{
		if(KEY_STATE_1 == SET) //按键已松开-->解锁并清空按键状态
		{
			KeyWakeLock_1 = 0;
			KeyFlag_1 = 0;
			JugeKeyStateFlag_1 = 0;
			RemoveKey10ms_1 = 0;
			KeyCount10ms_1 = 0;
			LongKeyProFlag_1 = 0;
		}
		return;
	}

	// if((0 == KeyFlag_1)&&(KEY_STATE_1==RESET))
	// {
	// 	KeyFlag_1=1;
	// }

	//按键中断标志
	if(KeyFlag_1)
	{
		if(++RemoveKey10ms_1 >= DEBOUNCE_TIME)
		{
			if(KEY_STATE_1 == RESET) //有效按下--》判断短按长按
			{
				RemoveKey10ms_1 = 0;
				JugeKeyStateFlag_1 = 1;
			}
			else //松开 无效按下
			{
				RemoveKey10ms_1 = 0;
				KeyFlag_1 = 0;
			}
			
			
		}
	}

	if(JugeKeyStateFlag_1)
	{
		
		if(++KeyCount10ms_1 <= LONG_PRESS_TIME) 
		{
			if(KEY_STATE_1 == SET) //松开-->短按
			{
				KeyCount10ms_1 = 0;
				KeyFlag_1 = 0;
				JugeKeyStateFlag_1 = 0;
				ShortKeyFlag_1 = 1;
				
				stu_sysparm_info.GotoSleepTime = 0;
				stu_sysparm_info.SysRunTimeCnt = 0;


			}
			
		}


		else  //长按1S
		{
			if(KEY_STATE_1 == SET) //松开
			{
				KeyCount10ms_1 = 0;
				KeyFlag_1 = 0;
				JugeKeyStateFlag_1 = 0;  //重新开始检测按键
				LongKeyProFlag_1 = 0;
			}
			else if((0 == LongKeyProFlag_1)&&(RESET == KEY_STATE_1)) //按下且处于按键检测中
			{
				LongKeyProFlag_1 = 1;  //防止重复检测 LongKeyFlag 一直为1
				LongKeyFlag_1 = 1;

				stu_sysparm_info.GotoSleepTime = 0;
				stu_sysparm_info.SysRunTimeCnt = 0;

			}
			
		}
		
	}


	
	
}	



/*

*/
void KeyEvent_Handle(void)////不充电按键处理事件
{

	if(stu_sysparm_info.WorkMode == MODE_SLEEP) //休眠状态下
	{
		if(ShortKeyFlag_1||LongKeyFlag_1)  //短按开机
		{
			ShortKeyFlag_1 = 0;
			LongKeyFlag_1 = 0;
			if((stu_sysparm_info.ErrCode == ERROR_OFF)&&(stu_sysparm_info.BatLevel >= 1))
			{
				SYS_USBDisENFlag = 0;	//开启放电
			}
			stu_sysparm_info.WorkMode = MODE_WORK;

			#if Uartdebug
			UartInit(UART_INIT_TX);
			uart_printf("\r\n");
			uart_printf("MODE_WORK");
			UartInit(UART_INIT_RX);
			#endif

		}

	}
	else if(stu_sysparm_info.WorkMode == MODE_WORK)
	{
		if (stu_sysparm_info.LEDMode)  // LED开启时
		{
			//短按 
			if(ShortKeyFlag_1)
			{
				ShortKeyFlag_1 = 0;
				if(stu_sysparm_info.BatLevel != 0)
				{
					stu_sysparm_info.LEDMode++;
					if(stu_sysparm_info.LEDMode > 3)
					{
						stu_sysparm_info.LEDMode = LED_MODE_OFF;
					}
				}


				#if Uartdebug
				UartInit(UART_INIT_TX);
				uart_printf("\r\n");
				uart_printf("LED_MODE_LIGHT");
				UartInit(UART_INIT_RX);
				#endif
			
			}

		}
		else  // LED关闭时
		{
			//短按 
			if(ShortKeyFlag_1)
			{
				ShortKeyFlag_1 = 0;
				if(stu_sysparm_info.BatLevel != 0)
				{
					stu_sysparm_info.LEDMode = LED_MODE_LIGHT;
				}

				#if Uartdebug
				UartInit(UART_INIT_TX);
				uart_printf("\r\n");
				uart_printf("LED_MODE_LIGHT");
				UartInit(UART_INIT_RX);
				#endif
			
			}
		}

		//长按 关机
		if(LongKeyFlag_1)
		{
			LongKeyFlag_1 = 0;
			SYS_USBDisENFlag = 1;
			stu_sysparm_info.WorkMode = MODE_SLEEP;
			stu_sysparm_info.LEDMode = LED_MODE_OFF;

			#if Uartdebug
			UartInit(UART_INIT_TX);
			uart_printf("\r\n");
			uart_printf("MODE_SLEEP");
			UartInit(UART_INIT_RX);
			#endif
		}



	}

		// //改为短按 长按开机
		// if(ShortKeyFlag_1)
		// {

		// 	ShortKeyFlag_1 = 0;

		// 	#if Uartdebug
		// 	UartInit(UART_INIT_TX);
		// 	uart_printf("\r\n");
		// 	uart_printf("ShortKeyFlag_1");
		// 	UartInit(UART_INIT_RX);
		// 	#endif
		
		// }
		

		// //按键按下显示首页
		// if(LongKeyFlag_1)
		// {
		// 	LongKeyFlag_1 = 0;

		// 	#if Uartdebug
		// 	UartInit(UART_INIT_TX);
		// 	uart_printf("\r\n");
		// 	uart_printf("LongKeyFlag_1");
		// 	UartInit(UART_INIT_RX);
		// 	#endif
		// }



}