#include "Display.h"


#if 1 
//-----------------休眠内容显示-----------------------------
static void ScreenShow_Sleep()
{
	// LED1_OPEN;
	// LED2_OPEN;
	// LED3_OPEN;
    // LED4_OPEN;

	LED1_CLOSE;
	LED2_CLOSE;
	LED3_CLOSE;
    LED4_CLOSE;

}

//-----------------工作内容显示-----------------------------
static void ScreenShow_Work() //100ms调用
{
    static bit state = 0;
    static xdata uchar blinkcnt = 0;
    static xdata uchar blinknum = 0;

    if(stu_sysparm_info.BatLevel == BAT_LEVEL_ZERO)
    {
        blinknum = 2;
    }
    else
    {
        blinknum = 5;
    }
    
    blinkcnt++;
    if(blinkcnt >= blinknum)
    {
        blinkcnt = 0;
        state = !state;
    }



    /*
    0 --> 闪烁30S停止电机  30S关机
    1 --> 1闪       234灭
    2 --> 1亮   2闪 34灭
    3 --> 12亮  3闪 4灭格
    4 --> 123亮  4闪 
    */

     switch (stu_sysparm_info.BatLevel)
     {
        case BAT_LEVEL_ZERO:  // 闪烁  30S停止电机  30S关机
        case BAT_LEVEL_ONE:
            if(state)
            {
                LED1_OPEN;
            }
            else
            {
                LED1_CLOSE;
            }
            LED2_CLOSE;
            LED3_CLOSE;
            LED4_CLOSE;
            break;

        case BAT_LEVEL_TWO:
            LED1_OPEN;
            if(state)
            {
                LED2_OPEN;
            }
            else
            {
                LED2_CLOSE;
            }
            LED3_CLOSE;
            LED4_CLOSE;
            break; 

        case BAT_LEVEL_THREE:
            LED1_OPEN;
            LED2_OPEN;
            if(state)
            {
                LED3_OPEN;
            }
            else
            {
                LED3_CLOSE;
            }
            LED4_CLOSE;
            break;

        case BAT_LEVEL_FOUR:
            LED1_OPEN;
            LED2_OPEN;
            LED3_OPEN;
            if(state)
            {
                LED4_OPEN;
            }
            else
            {
                LED4_CLOSE;
            }
            break;

        default:
            break;
     }
    

}


//-----------------充电内容显示-----------------------------
static void ScreenShow_Charge()//100ms调用
{
    static xdata uchar cnt = 0;
    static xdata uchar blinkcnt = 0;

    blinkcnt++;
    if(blinkcnt >= 5)
    {
        blinkcnt = 0;
        cnt++;
    }


    /*
    0 --> 1-4 灭4格
    1 --> 1-4 灭4格
    2 --> 2-4 灭3格
    3 --> 3-4 灭2格
    4 --> 4-4 灭1格
    */
    if(cnt >= 6)
    {
        if(stu_sysparm_info.BatLevel <= BAT_LEVEL_ONE)
        {
            cnt = 1;
        }
        else
        {
            cnt = stu_sysparm_info.BatLevel;
        }
    }

    switch (cnt)
    {
        // case 0:
        //     LED1_LOW;
        //     break;

        case 1:
            LED1_OPEN;
            break;

        case 2:
            LED1_OPEN;
            LED2_OPEN;
            break;

        case 3:
            LED1_OPEN;
            LED2_OPEN;
            LED3_OPEN;
            break;

        case 4:
            LED1_OPEN;
            LED2_OPEN;
            LED3_OPEN;
            LED4_OPEN;
            break;

        case 5:  //电池灭
            if(stu_sysparm_info.BatLevel <= BAT_LEVEL_ONE) //灭4个
            {
                LED1_CLOSE;
                LED2_CLOSE;
                LED3_CLOSE;
                LED4_CLOSE;
            }
            else if(stu_sysparm_info.BatLevel == BAT_LEVEL_TWO) //灭3个
            {
                LED1_CLOSE;
                LED2_OPEN;
                LED3_OPEN;
                LED4_OPEN;
            }
            else if(stu_sysparm_info.BatLevel == BAT_LEVEL_THREE) //灭2个
            {
                LED1_OPEN;
                LED2_OPEN;
                LED3_CLOSE;
                LED4_CLOSE;
            }
            else if(stu_sysparm_info.BatLevel == BAT_LEVEL_FOUR) //灭1个
            {
                LED1_OPEN;
                LED2_OPEN;
                LED3_OPEN;
                LED4_CLOSE;
            }
            break;

        default:
            break;
    }

    

}

//-----------------充满内容显示-----------------------------
static void ScreenShow_Chargefull()
{
	LED1_OPEN;
	LED2_OPEN;
	LED3_OPEN;
	LED4_OPEN;
}


//-----------------错误显示-----------------------------
static void ScreenShow_Error() //100ms调用
{

    //所用灯快闪3秒关机
    static bit state = 1;
    static xdata uchar blinkcnt = 0;

    blinkcnt++;
    if(blinkcnt >= 5)
    {
        blinkcnt = 0;
        state = !state;
    }

	if(state)
	{
		LED1_OPEN;LED2_OPEN;LED3_OPEN;LED4_OPEN;                //4灯全亮
	}
	else
	{
		LED1_CLOSE;LED2_CLOSE;LED3_CLOSE;LED4_CLOSE;             //4灯全灭
	}

}

//-------------------屏幕内容显示-----------------------------
void ScreenShow_Content(void)  //100ms调用
{
    if(stu_sysparm_info.ErrCode == ERROR_OFF)
    {
        switch (stu_sysparm_info.WorkMode)
        {
            case MODE_SLEEP:
                ScreenShow_Sleep();
				break;

			case MODE_WORK:
				ScreenShow_Work();
				break;

			case MODE_CHARGE:
                ScreenShow_Charge();
				break;

			case MODE_CHAFULL:
                ScreenShow_Chargefull();
				break;

			default:
				break;
        }
    }
    else
    {
        if(stu_sysparm_info.WorkMode != MODE_SLEEP)
        {
            ScreenShow_Error();
        }
        else
        {
            ScreenShow_Sleep();
        }
    }    


}

#endif
