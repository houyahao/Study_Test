#include "charge.h"



/**
	* @brief  设置PWMn的输出模式
  * @param  num: PWM0-PWM7
	*         mode: 输出模式(独立/互补)
  * @retval None
	*/
static void pwm_set_out_mode(PWM_NUM_ENUM num, PWM_MODE_ENUM mode)
{
	PWM_N_ENUM n;
	
	if((num == PWM0)||(num == PWM1))
	{
		n = PWM0_1;
	}
	else if((num == PWM2)||(num == PWM3))
	{
		n = PWM2_3;
	}
	else if((num == PWM4)||(num == PWM5))
	{
		n = PWM4_5;
	}
	
	if(mode == PWM_MODE_INDP)
	{
		if(num == PWM0)
		{
			PWM0CFG &= 0xF7;
		}
		else if(num == PWM2)
		{
			PWM2CFG &= 0xF7;
		}
	}
	else if(mode == PWM_MODE_COMP)
	{
		if(num == PWM0)
		{
			PWM0CFG |= 0x08; 
		}
		else if(num == PWM2)
		{
			PWM2CFG |= 0x08; 
		}
	}
	else if(mode == PWM_MODE_OUT)
	{
		if(num == PWM4)
		{
			PWM4CFG &= 0xBf; 
		}
		else if(num == PWM5)
		{
			PWM4CFG &= 0x7F; 
		}
	}
}

/**
	* @brief  设置PWMn的预分频
  * @param  num: PWM0-PWM7
	*         pdiv: 预分频值(0-15)
  * @retval None
	*/
static void pwm_pdiv(PWM_NUM_ENUM num, char pdiv)
{
	PWM_N_ENUM n;
	
	if((pdiv<0)||(pdiv>15))
	{
		/* error : out of range */
		return;
	}
	
	if((num == PWM0)||(num == PWM1))
	{
		n = PWM0_1;
		PWM0PDIV = pdiv;
	}
	else if((num == PWM2)||(num == PWM3))
	{
		n = PWM2_3;
		PWM2PDIV = pdiv;		
	}
}


static void pwm_set_div(PWM_NUM_ENUM num, int div)
{
	if(div<0) 
	{
		div = 0;
	}
	else if(div > 4095)
	{
		div = 4095;
	}

	
	//pwm_set_index(num);
	if(num == PWM0)
	{
		PWM0DIVH = (div>>8)&0xFF;
		PWM0DIVL = div&0xFF;
	}
	else if(num == PWM1)
	{	
		PWM1DIVH = (div>>8)&0xFF;
		PWM1DIVL = div&0xFF;
	}
	else if(num == PWM2)
	{	
		PWM2DIV = (div > 0xFF) ? 0xFF : (div & 0xFF);
	}
	else if(num == PWM3)
	{
		PWM3DIV = (div > 0xFF) ? 0xFF : (div & 0xFF);
	}
	else if(num == PWM4)
	{
		PWM4DIVH = (div>>8)&0xFF;
		PWM4DIVL = div&0xFF;
	}
	else if(num == PWM5)
	{	
		PWM5DIVH = (div>>8)&0xFF;
		PWM5DIVL = div&0xFF;
	}
}


/**
	* @brief  设置PWMn的占空比
  * @param  num: PWM0-PWM7
	*         duty: duty值(0-4095)
  * @retval None
	*/
static void pwm_set_duty(PWM_NUM_ENUM num, int duty)
{
	if(duty<0) 
	{
		duty = 0;
	}
	else if(duty > 4095)
	{
		duty = 4095;
	}
	
	//pwm_set_index(num);
	if(num == PWM0)
	{
		PWM0DUTH = (duty>>8)&0xFF;
		PWM0DUTL = duty&0xFF;
	}
	else if(num == PWM1)
	{
		PWM1DUTH = (duty>>8)&0xFF;
		PWM1DUTL = duty&0xFF;
	}
	else if(num == PWM2)
	{
		PWM2DUT = (duty > 0xFF) ? 0xFF : (duty & 0xFF);
	}
	else if(num == PWM3)
	{
		PWM3DUT = (duty > 0xFF) ? 0xFF : (duty & 0xFF);
	}
	else if(num == PWM4)
	{
		PWM4DUTH = (duty>>8)&0xFF;
		PWM4DUTL = duty&0xFF;
	}
	else if(num == PWM5)
	{
		PWM5DUTH = (duty>>8)&0xFF;
		PWM5DUTL = duty&0xFF;
	}
}

/**
	* @brief  设置PWMn的时钟源
  * @param  num: PWM0-PWM7
	*         clk: 时钟源
  * @retval None
	*/
static void pwm_set_source_clk(PWM_NUM_ENUM num, PWM_CLK_ENUM clk )
{
	PWM_N_ENUM n;
	
	if((clk<0)||(clk>3))
	{
		/* error : out of range */
		return;
	}
	
	if((num == PWM0)||(num == PWM1))
	{
		n = PWM0_1;
	}
	else if((num == PWM2)||(num == PWM3))
	{
		n = PWM2_3; 
	}
	if((num == PWM0)||(num == PWM1))
	{
		PWM0CFG &= 0xFC;
		PWM0CFG |= clk;
	}
	else if((num == PWM2)||(num == PWM3))
	{
		PWM2CFG &= 0xFC;
		PWM2CFG |= clk;
	}
}

/**
	* @brief  使能PWMn
  * @param  num: PWM0-PWM7
  * @retval None
	*/
static void pwm_enable(PWM_NUM_ENUM num)
{
	PWMEN |= (0x01<<num);
}

//-------------------充电初始化-----------------------------
void ChargeInit(void)
{
	/*  PWM4和PWM5只能选择HRC时钟，没有预分频，12位分频可调 */	
	P13_FUN_PWM3;													//配置P13为PWM功能
	pwm_set_out_mode(PWM3,PWM_MODE_OUT);  //设置PWM3为PWM模式
	// pwm_set_div(PWM3, 4095) ;              //设置PWM3的分频,输出波形频率为HRC/(999+1) = 27M/1000=27K
	// pwm_set_div(PWM3, 1199) ;              //设置PWM3的分频,输出波形频率为HRC/(999+1) = 24M/1200=20K  
	// pwm_set_div(PWM3, 470) ;              //设置PWM3的分频,输出波形频率为HRC/(999+1) = 24M/480=50K  
	// pwm_set_div(PWM3, 239) ;              //设置PWM3的分频,输出波形频率为HRC/(999+1) = 24M/240=100K  
	pwm_set_div(PWM3, 119);              //设置PWM3的分频,输出波形频率为HRC/(999+1) = 24M/120=200K 
	pwm_set_duty(PWM3, 0) ;             //设置PWM3的占空比为DUT/(DIV+1)
	pwm_enable(PWM3) ;                    //使能PWM3
}


//-------------------充电PWM-----------------------------
void ChargeRun(uchar duty)
{

	if(duty >= 120)
	{
		return;
	}

	pwm_set_duty(PWM3, duty) ;             //设置PWM3的占空比为DUT/(DIV+1)
	            
}



//------------------- 充电控制 -----------------------------
// PWM 周期 119，占空比范围 0 ~ 96（对应 0 ~ 80%）
// 目标：涓流 500mA，1A，快充 3000mA
/*
电流(30mΩ采样)   ChargeCur(ADC码)        ChargeValue(0.1占空比步进)
200mA            12                      实际值需按样机实测标定
400mA            24                      实际值需按样机实测标定
1000mA           60                      实际值需按样机实测标定
3000mA           180                     实际值需按样机实测标定

换算：12位ADC，基准2.048V，1 LSB=0.5mV
      ChargeCur = I(mA) × 30mΩ / 0.5mV = I(mA) × 0.06
      I(mA) = ChargeCur × 50 / 3 ≈ 16.67 × ChargeCur
*/
#define C_DUTY_MAX       960      // 最大ChargeValue=960（duty=96，96/120=80%），防止过冲
#define C_CUR_200mA      12         // 涓流充电目标电流
#define C_CUR_400mA      24         // 涓流充电目标电流
#define C_CUR_1A         60        // 1A 充电目标电流
#define C_CUR_3A         180        // 3A 快充目标电流
#define C_ERR_BAND       1         // 死区

void ChargeControl(void)  // 1ms 执行一次
{
   unsigned char target = C_CUR_400mA;  // 当前目标电流
   unsigned char step;                  // 本次调节步长
   int err;                             // 目标电流 - 实际电流

   //========== 选择目标电流 ==========
   if ((stu_sysparm_info.BatVoltage <= 12000)||
       (stu_sysparm_info.BatLevel_1000 >= 998)||
		(stu_sysparm_info.BatVoltage <= 16500 && stu_sysparm_info.BatLevel_1000 == 1000))
   {
       // 电量异常或 >=99.8%，涓流充电
       target = C_CUR_400mA;
   }
	//16534  // 98.4% 线性插值
   else if (stu_sysparm_info.BatLevel_1000 >= 984)
   {
       // 恒压阶段 98.4% ~ 99.8%：target 从 180(3A) 均匀降到 24(400mA)
       // 984 -> 180，998 -> 24，14 个步进共降 156，每档约降 11.1
       int tmp = (int)C_CUR_3A -
                 (((int)stu_sysparm_info.BatLevel_1000 - 984) *
                  ((int)C_CUR_3A - (int)C_CUR_400mA)) / 14;

       // 限幅，防止异常值导致越界
       if (tmp < C_CUR_400mA)
           tmp = C_CUR_400mA;
       if (tmp > C_CUR_3A)
           tmp = C_CUR_3A;

       target = (unsigned char)tmp;
   }
   else if (stu_sysparm_info.ChargeDetNum < 3900)
   {
       target = C_CUR_200mA;            // 输入电压偏低/弱适配器，小电流充电
   }
   else if (stu_sysparm_info.ChargeDetNum <= 4200)  // 3900~4200: 5V1A适配器
   {
       target = C_CUR_1A;               // 5V1A适配器，限流1A
   }
   else
   {
       target = C_CUR_3A;               // >4200: 5V3A适配器，快充3A
   }

   //========== 计算电流误差 ==========
   err = (int)target - (int)stu_sysparm_info.ChargeCur;

   //========== 变步长调节 + 死区 ==========
   if (err > C_ERR_BAND)
       step = 1;
   else if (err < -C_ERR_BAND)
       step = 1;
   else
       step = 0;

   if (step)
   {
       if (err > 0)             // 实际电流小于目标，增大占空比
       {
           if (stu_sysparm_info.ChargeValue >= C_DUTY_MAX)
           {
               stu_sysparm_info.ChargeValue = C_DUTY_MAX;
           }
           else
           {
				if(SYS_ChargeFastFg == 0)  //慢速调节
				{
					if(stu_sysparm_info.ChargeValue <= 666)
					{
						stu_sysparm_info.ChargeValue+=20;
					}
					else
					{
						stu_sysparm_info.ChargeValue++;
					}

				}
				else
				{
					stu_sysparm_info.ChargeValue++;
				}
           }
       }
       else                     // 实际电流大于目标，减小占空比
       {
           if (stu_sysparm_info.ChargeValue <= 0)
           {
               stu_sysparm_info.ChargeValue = 0;
           }
           else
           {
				if(SYS_ChargeFastFg == 0)  //慢速调节
				{
					if(stu_sysparm_info.ChargeValue >= 20)
					{
						stu_sysparm_info.ChargeValue-=10;
					}
				}
				else
				{
               		stu_sysparm_info.ChargeValue--;
				}
           }
       }
   }
}


