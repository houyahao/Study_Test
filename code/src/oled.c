#include "oled.h"
#include "oledfont.h"  	 


u8 OLED_GRAM[80][4] = {0};



code unsigned char  bat0_2408[] =
{
	0x7E,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0xFF,0x7E,
	0x3C,0x18,0x00,0x00,0x00,0x00,0x00,0x00,/*"未命名文件",0*/
};


code unsigned char  bat1_2408[] =
{
	0x7E,0x81,0xFF,0xFF,0xFF,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0x81,0xFF,0x7E,
	0x3C,0x18,0x00,0x00,0x00,0x00,0x00,0x00,/*"未命名文件",0*/
};


code unsigned char  bat2_2408[] =
{
	0x7E,0x81,0xFF,0xFF,0xFF,0x81,0xFF,0xFF,0xFF,0x81,0x81,0x81,0x81,0x81,0xFF,0x7E,
	0x3C,0x18,0x00,0x00,0x00,0x00,0x00,0x00,/*"未命名文件",0*/
};

code unsigned char  bat3_2408[] =
{
	0x7E,0x81,0xFF,0xFF,0xFF,0x81,0xFF,0xFF,0xFF,0x81,0xFF,0xFF,0xFF,0x81,0xFF,0x7E,
	0x3C,0x18,0x00,0x00,0x00,0x00,0x00,0x00/*"未命名文件",0*/
};/*"未命名文件",0*/



code unsigned char  batdisappear_2408[] =
{
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};


//反显函数
void OLED_ColorTurn(u8 i)
{
	if(i==0)
		{
			OLED_WR_Byte(0xA6,OLED_CMD);//正常显示
		}
	if(i==1)
		{
			OLED_WR_Byte(0xA7,OLED_CMD);//反色显示
		}
}



//屏幕旋转180度
void OLED_DisplayTurn(u8 i)
{
	if(i==0)
		{
			OLED_WR_Byte(0xC8,OLED_CMD);//正常显示
			OLED_WR_Byte(0xA1,OLED_CMD);
		}
	if(i==1)
		{
			OLED_WR_Byte(0xC0,OLED_CMD);//反转显示
			OLED_WR_Byte(0xA0,OLED_CMD);
		}
}

//延时
void IIC_delay(void)
{
	u8 t=3;
	while(t--);
}

//起始信号
void I2C_Start(void)
{
	
	OLED_SDA_Set();
	IIC_delay();			/* SDA high before SCL: START setup time */
	OLED_SCL_Set();
	IIC_delay();
	OLED_SDA_Clr();
	IIC_delay();
	OLED_SCL_Clr();
	IIC_delay();
}

//结束信号
void I2C_Stop(void)
{
	OLED_SDA_Clr();
	IIC_delay();
	OLED_SCL_Set();
	IIC_delay();
	OLED_SDA_Set();
	IIC_delay();			/* tBUF: bus idle time before the next START */
}

//等待信号响应
void I2C_WaitAck(void) //测数据信号的电平
{
	OLED_SDA_Set();
	IIC_delay();
	OLED_SCL_Set();
	IIC_delay();
	OLED_SCL_Clr();
	IIC_delay();
	IIC_delay();
	IIC_delay();
}

//写入一个字节
void Send_Byte(u8 dat)
{
	u8 i;
	for(i=0;i<8;i++)
	{
		if(dat&0x80)//将dat的8位从最高位依次写入
		{
			OLED_SDA_Set();
    }
		else
		{
			OLED_SDA_Clr();
    }
		IIC_delay();
		IIC_delay();
		OLED_SCL_Set();
		IIC_delay();
		OLED_SCL_Clr();//将时钟信号设置为低电平
		dat<<=1;
		IIC_delay();
  }
}

//发送一个字节
//mode:数据/命令标志 0,表示命令;1,表示数据;
void OLED_WR_Byte(u8 dat,u8 mode)
{
	I2C_Start();
	Send_Byte(0x78);
	I2C_WaitAck();
	if(mode){Send_Byte(0x40);}
  else{Send_Byte(0x00);}
	I2C_WaitAck();
	Send_Byte(dat);
	I2C_WaitAck();
	I2C_Stop();
}

//开启OLED显示 
void OLED_DisPlay_On(void)
{
	OLED_WR_Byte(0x8D,OLED_CMD);//电荷泵使能
	OLED_WR_Byte(0x14,OLED_CMD);//开启电荷泵
	OLED_WR_Byte(0xAF,OLED_CMD);//点亮屏幕
}

//关闭OLED显示 
void OLED_DisPlay_Off(void)
{
	OLED_WR_Byte(0x8D,OLED_CMD);//电荷泵使能
	OLED_WR_Byte(0x10,OLED_CMD);//关闭电荷泵
	OLED_WR_Byte(0xAE,OLED_CMD);//关闭屏幕
}

//更新显存到OLED	
void OLED_Refresh(void)
{
	u8 i,n;
	for(i=0;i<4;i++)
	{
		OLED_WR_Byte(0xb0+i,OLED_CMD); //设置行起始地址
		OLED_WR_Byte(0x00,OLED_CMD);   //设置低列起始地址
		OLED_WR_Byte(0x12,OLED_CMD);   //设置高列起始地址
		I2C_Start();
		Send_Byte(0x78);
		I2C_WaitAck();
		Send_Byte(0x40);
		I2C_WaitAck();
		for(n=0;n<64;n++)
		{
			Send_Byte(OLED_GRAM[n][i]);
			I2C_WaitAck();
		}
		I2C_Stop();
  }

}
//清屏函数
void OLED_Clear(void)
{
	u8 i,n;
	for(i=0;i<4;i++)
	{
	   for(n=0;n<64;n++)
			{
			 OLED_GRAM[n][i]=0;//清除所有数据
			}
  }
	OLED_Refresh();//更新显示
}

//画点 
//x:0~127
//y:0~63
//t:1 填充 0,清空	
void OLED_DrawPoint(u8 x,u8 y,u8 t)
{
	u8 i,m,n;
	i=y/8;
	m=y%8;
	n=1<<m;
	if(t){OLED_GRAM[x][i]|=n;}
	else
	{
		OLED_GRAM[x][i]=~OLED_GRAM[x][i];
		OLED_GRAM[x][i]|=n;
		OLED_GRAM[x][i]=~OLED_GRAM[x][i];
	}
}

//画线
//x1,y1:起点坐标
//x2,y2:结束坐标
void OLED_DrawLine(u8 x1,u8 y1,u8 x2,u8 y2,u8 mode)
{
	u16 t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance;
	int incx,incy,uRow,uCol;
	delta_x=x2-x1; //计算坐标增量 
	delta_y=y2-y1;
	uRow=x1;//画线起点坐标
	uCol=y1;
	if(delta_x>0)incx=1; //设置单步方向 
	else if (delta_x==0)incx=0;//垂直线 
	else {incx=-1;delta_x=-delta_x;}
	if(delta_y>0)incy=1;
	else if (delta_y==0)incy=0;//水平线 
	else {incy=-1;delta_y=-delta_x;}
	if(delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
	else distance=delta_y;
	for(t=0;t<distance+1;t++)
	{
		OLED_DrawPoint(uRow,uCol,mode);//画点
		xerr+=delta_x;
		yerr+=delta_y;
		if(xerr>distance)
		{
			xerr-=distance;
			uRow+=incx;
		}
		if(yerr>distance)
		{
			yerr-=distance;
			uCol+=incy;
		}
	}
}
//x,y:圆心坐标
//r:圆的半径
void OLED_DrawCircle(u8 x,u8 y,u8 r)
{
	int a, b,num;
    a = 0;
    b = r;
    while(2 * b * b >= r * r)      
    {
        OLED_DrawPoint(x + a, y - b,1);
        OLED_DrawPoint(x - a, y - b,1);
        OLED_DrawPoint(x - a, y + b,1);
        OLED_DrawPoint(x + a, y + b,1);
 
        OLED_DrawPoint(x + b, y + a,1);
        OLED_DrawPoint(x + b, y - a,1);
        OLED_DrawPoint(x - b, y - a,1);
        OLED_DrawPoint(x - b, y + a,1);
        
        a++;
        num = (a * a + b * b) - r*r;//计算画的点离圆心的距离
        if(num > 0)
        {
            b--;
            a--;
        }
    }
}

/**
 * @brief  填充圆（实心圆，按行填充优化版，已消除左右凸起）
 * @param  x : 圆心横坐标（0~127）
 * @param  y : 圆心纵坐标（0~63）
 * @param  r : 圆半径
 * @param  t : 1 = 填充(置亮点)，0 = 清空(抹掉点)
 * @note   对每一行 dy，先求出该行在圆内的最大水平半宽 dx，
 *         然后从 x-dx 到 x+dx 连续画一条水平线。
 * @note   求解 dx 的条件用严格小于 < r2：
 *         (dx+1)? + dy? < r?  才继续增大 dx。
 *         这样 dy=0 的赤道行不会取到 r 这个边界值，
 *         左右就不会比相邻行多出 1 像素（消除“小凸起”）。
 */
void OLED_FillCircle(u8 x, u8 y, u8 r, u8 t)
{
    int dy, dx;               // dy:纵向偏移  dx:该行在圆内的最大横向半宽
    int px, py;               // 实际屏幕坐标（用有符号 int，便于越界判断）
    int r2 = (int)r * (int)r; // 半径平方

    /* 逐行扫描：dy 从 -r 到 +r */
    for(dy = -(int)r; dy <= (int)r; dy++)
    {
        py = (int)y + dy;                 // 当前行纵坐标
        if(py < 0 || py > 63) continue;   // 超出屏幕高度(0~63)，跳过

        /* 求当前行在圆内的最大横向半宽 dx：
           条件用严格小于 < r2，避免赤道行取到边界 r */
        dx = 0;
        while((dx + 1) * (dx + 1) + dy * dy < r2)
        {
            dx++;
        }

        /* 从 x-dx 到 x+dx 画一整条水平线 */
        for(px = (int)x - dx; px <= (int)x + dx; px++)
        {
            if(px >= 0 && px < 128)       // 横向越界判断
            {
                OLED_DrawPoint((u8)px, (u8)py, t); // 画点
            }
        }
    }
}

//在指定位置显示一个字符,包括部分字符
//x:0~127
//y:0~63
//size1:选择字体 6x8/6x12/8x16/12x24
//mode:0,反色显示;1,正常显示
void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 size1,u8 mode)
{
	u8 i,m,temp,size2,chr1;
	u8 x0=x,y0=y;
	if(size1==8)size2=6;
	else size2=(size1/8+((size1%8)?1:0))*(size1/2);  //得到字体一个字符对应点阵集所占的字节数
	chr1=chr-' ';  //计算偏移后的值
	for(i=0;i<size2;i++)
	{
		if(size1==8)
			  {temp=asc2_0806[chr1][i];} //调用0806字体
		else if(size1==12)
        {temp=asc2_1206[chr1][i];} //调用1206字体
		else if(size1==16)
        {temp=asc2_1608[chr1][i];} //调用1608字体
		else if(size1==24)
        {temp=asc2_2412[chr1][i];} //调用2412字体
		else return;
		for(m=0;m<8;m++)
		{
			if(temp&0x01)OLED_DrawPoint(x,y,mode);
			else OLED_DrawPoint(x,y,!mode);
			temp>>=1;
			y++;
		}
		x++;
		if((size1!=8)&&((x-x0)==size1/2))
		{x=x0;y0=y0+8;}
		y=y0;
  }
}


//显示字符串
//x,y:起点坐标  
//size1:字体大小 
//*chr:字符串起始地址 
//mode:0,反色显示;1,正常显示
void OLED_ShowString(u8 x,u8 y,u8 *chr,u8 size1,u8 mode)
{
	while((*chr>=' ')&&(*chr<='~'))//判断是不是非法字符!
	{
		OLED_ShowChar(x,y,*chr,size1,mode);
		if(size1==8)x+=6;
		else x+=size1/2;
		chr++;
  }
}

//m^n
u32 OLED_Pow(u8 m,u8 n)
{
	u32 result=1;
	while(n--)
	{
	  result*=m;
	}
	return result;
}

//显示数字
//x,y :起点坐标
//num :要显示的数字
//len :数字的位数
//size:字体大小
//mode:0,反色显示;1,正常显示
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size1,u8 mode)
{
	u8 t,temp,m=0;
	if(size1==8)m=2;
	for(t=0;t<len;t++)
	{
		temp=(num/OLED_Pow(10,len-t-1))%10;
			if(temp==0)
			{
				OLED_ShowChar(x+(size1/2+m)*t,y,'0',size1,mode);
      }
			else 
			{
			  OLED_ShowChar(x+(size1/2+m)*t,y,temp+'0',size1,mode);
			}
  }
}

//显示汉字
//x,y:起点坐标
//num:汉字对应的序号
//mode:0,反色显示;1,正常显示
void OLED_ShowChinese(u8 x,u8 y,u8 num,u8 size1,u8 mode)
{
	u8 m,temp;
	u8 x0=x,y0=y;
	u16 i,size3=(size1/8+((size1%8)?1:0))*size1;  //得到字体一个字符对应点阵集所占的字节数
	for(i=0;i<size3;i++)
	{
		if(size1==12)
				{temp=Hzk0[num][i];}//调用12*12字体
		else if(size1==16)
				{temp=Hzk1[num][i];}//调用16*16字体
		else if(size1==24)
				{temp=Hzk2[num][i];}//调用24*24字体
		else if(size1==32)       
				{temp=Hzk3[num][i];}//调用32*32字体
		else if(size1==64)
				{temp=Hzk4[num][i];}//调用64*64字体
		else return;
		for(m=0;m<8;m++)
		{
			if(temp&0x01)OLED_DrawPoint(x,y,mode);
			else OLED_DrawPoint(x,y,!mode);
			temp>>=1;
			y++;
		}
		x++;
		if((x-x0)==size1)
		{x=x0;y0=y0+8;}
		y=y0;
	}
}

//num 显示汉字的个数
//space 每一遍显示的间隔
//mode:0,反色显示;1,正常显示
void OLED_ScrollDisplay(u8 num,u8 space,u8 mode)
{
	u8 i,n,t=0,m=0,r;
	while(1)
	{
		if(m==0)
		{
	    OLED_ShowChinese(64,8,t,16,mode); //写入一个汉字保存在OLED_GRAM[][]数组中
			t++;
		}
		if(t==num)
			{
				for(r=0;r<16*space;r++)      //显示间隔
				 {
					for(i=1;i<80;i++)
						{
							for(n=0;n<4;n++)
							{
								OLED_GRAM[i-1][n]=OLED_GRAM[i][n];
							}
						}
           OLED_Refresh();
				 }
        t=0;
      }
		m++;
		if(m==16){m=0;}
		for(i=1;i<80;i++)   //实现左移
		{
			for(n=0;n<4;n++)
			{
				OLED_GRAM[i-1][n]=OLED_GRAM[i][n];
			}
		}
		OLED_Refresh();
	}
}

//x,y：起点坐标
//sizex,sizey,图片长宽
//BMP[]：要写入的图片数组
//mode:0,反色显示;1,正常显示
void OLED_ShowPicture(u8 x,u8 y,u8 sizex,u8 sizey,u8 BMP[],u8 mode)
{
	u16 j=0;
	u8 i,n,temp,m;
	u8 x0=x,y0=y;
	sizey=sizey/8+((sizey%8)?1:0);
	for(n=0;n<sizey;n++)
	{
		 for(i=0;i<sizex;i++)
		 {
				temp=BMP[j];
				j++;
				for(m=0;m<8;m++)
				{
					if(temp&0x01)OLED_DrawPoint(x,y,mode);
					else OLED_DrawPoint(x,y,!mode);
					temp>>=1;
					y++;
				}
				x++;
				if((x-x0)==sizex)
				{
					x=x0;
					y0=y0+8;
				}
				y=y0;
     }
	 }
}


//OLED的初始化
void OLED_Init(void)
{
	// GPIO_InitTypeDef  GPIO_InitStructure;
 	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	 //使能A端口时钟
	// GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;	 
 	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; 		 //推挽输出
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//速度50MHz
 	// GPIO_Init(GPIOA, &GPIO_InitStructure);	  //初始化PA0,1
 	// GPIO_SetBits(GPIOA,GPIO_Pin_0|GPIO_Pin_1);

	// GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;	 
 	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	// GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//速度50MHz
 	// GPIO_Init(GPIOA, &GPIO_InitStructure);	  //初始化PA2
 	// GPIO_SetBits(GPIOA,GPIO_Pin_2);

    // P06_FUN_OPR_OUTPUT;        /* P06: SDA */
    P06 = 1;
    // P07_FUN_OPR_OUTPUT;            /* P07: SCL */
    P07 = 1;
    // P12_FUN_OUTPUT;          /* P12: RES */
    P12 = 1;

	OLED_RES_Clr();
	Delay_ms(120);
	OLED_RES_Set();
	Delay_ms(50);

// 	OLED_WR_Byte(0xAE,OLED_CMD); /*display off*/
// 	Delay_ms(1);
//   OLED_WR_Byte(0x00,OLED_CMD); /*set lower column address*/ 
//   OLED_WR_Byte(0x12,OLED_CMD); /*set higher column address*/
// 	OLED_WR_Byte(0x00,OLED_CMD); /*set display start line*/ 
// 	OLED_WR_Byte(0xB0,OLED_CMD); /*set page address*/ 
// 	OLED_WR_Byte(0x81,OLED_CMD); /*contract control*/ 
// 	OLED_WR_Byte(0xff,OLED_CMD); /*128*/ 
// 	OLED_WR_Byte(0xA1,OLED_CMD); /*set segment remap*/ 
// 	OLED_WR_Byte(0xA6,OLED_CMD); /*normal / reverse*/ 
// 	OLED_WR_Byte(0xA8,OLED_CMD); /*multiplex ratio*/ 
// 	OLED_WR_Byte(0x1F,OLED_CMD); /*duty = 1/32*/ 
// 	OLED_WR_Byte(0xC8,OLED_CMD); /*Com scan direction*/ 
// 	OLED_WR_Byte(0xD3,OLED_CMD); /*set display offset*/ 
// 	OLED_WR_Byte(0x00,OLED_CMD); 
// 	OLED_WR_Byte(0xD5,OLED_CMD); /*set osc division*/ 
// 	OLED_WR_Byte(0x80,OLED_CMD); 
// 	OLED_WR_Byte(0xD9,OLED_CMD); /*set pre-charge period*/ 
// 	OLED_WR_Byte(0x1f,OLED_CMD); 
// 	OLED_WR_Byte(0xDA,OLED_CMD); /*set COM pins*/ 
// 	OLED_WR_Byte(0x12,OLED_CMD); 
// 	OLED_WR_Byte(0xdb,OLED_CMD); /*set vcomh*/ 
// 	OLED_WR_Byte(0x40,OLED_CMD); 
// 	OLED_WR_Byte(0x8d,OLED_CMD); /*set charge pump enable*/ 
// 	OLED_WR_Byte(0x14,OLED_CMD);
// 	OLED_Clear();
// 	OLED_WR_Byte(0xAF,OLED_CMD); /*display ON*/ 

  	OLED_WR_Byte(0xAE,OLED_CMD); /*关闭显示*/
	Delay_ms(2);
	OLED_WR_Byte(0x00,OLED_CMD); /*设置低列地址*/
	Delay_ms(2);
	OLED_WR_Byte(0x12,OLED_CMD); /*设置高列地址*/
	Delay_ms(2);
	OLED_WR_Byte(0x00,OLED_CMD); /*设置显示起始行*/
	Delay_ms(2);
	OLED_WR_Byte(0xB0,OLED_CMD); /*设置页地址*/
	Delay_ms(2);
	OLED_WR_Byte(0x81,OLED_CMD); /*对比度控制*/
	Delay_ms(2);
	OLED_WR_Byte(0xFF,OLED_CMD); /*对比度值 255*/
	Delay_ms(2);
	OLED_WR_Byte(0xA1,OLED_CMD); /*设置段重映射*/
	Delay_ms(2);
	OLED_WR_Byte(0xA6,OLED_CMD); /*正常/反转显示*/
	Delay_ms(2);
	OLED_WR_Byte(0xA8,OLED_CMD); /*多路复用比*/
	Delay_ms(2);    
	OLED_WR_Byte(0x1F,OLED_CMD); /*占空比 = 1/32*/
	Delay_ms(2);    
	OLED_WR_Byte(0xC8,OLED_CMD); /*COM 扫描方向*/
	Delay_ms(2);
	OLED_WR_Byte(0xD3,OLED_CMD); /*设置显示偏移*/
	Delay_ms(2);
	OLED_WR_Byte(0x00,OLED_CMD); 
	Delay_ms(2);
	OLED_WR_Byte(0xD5,OLED_CMD); /*设置振荡器分频*/
	Delay_ms(2);
	OLED_WR_Byte(0x80,OLED_CMD); 
	Delay_ms(2);
	OLED_WR_Byte(0xD9,OLED_CMD); /*设置预充电周期*/
	Delay_ms(2);
	OLED_WR_Byte(0XF1,OLED_CMD); 
	Delay_ms(2);
	OLED_WR_Byte(0xDA,OLED_CMD); /*设置 COM 引脚*/
	Delay_ms(2);
	OLED_WR_Byte(0x12,OLED_CMD); 
	Delay_ms(2);
	OLED_WR_Byte(0xdb,OLED_CMD); /*设置 VCOMH*/
	Delay_ms(2);
	OLED_WR_Byte(0x40,OLED_CMD); 
	Delay_ms(2);

	/* ----- 开启内部升压 ----- */
	OLED_WR_Byte(0x8d,OLED_CMD); /*使能电荷泵*/
	Delay_ms(2);
	OLED_WR_Byte(0x14,OLED_CMD);
	Delay_ms(100);  // ? 这里强烈建议等100ms，让内部飞电容把高压（7.5V）充满

	OLED_Clear();   // 清屏
	Delay_ms(10);

	/* ----- 开启显示 ----- */
	OLED_WR_Byte(0xAF,OLED_CMD); /*开启显示*/
	Delay_ms(20);  // ? 开显示后等100ms，等屏幕发光稳定

}

//把电池栏(第0页前24列)再推一遍
//整屏刷新偶发单字节采错时会留下竖杠或外框缺口, 再发一次同样的数据把它盖回去
void OLED_RefreshBat(void)
{
	u8 n;
	OLED_WR_Byte(0xb0,OLED_CMD);	//第0页
	OLED_WR_Byte(0x00,OLED_CMD);	//设置低列起始地址
	OLED_WR_Byte(0x12,OLED_CMD);	//设置高列起始地址
	I2C_Start();
	Send_Byte(0x78);
	I2C_WaitAck();
	Send_Byte(0x40);
	I2C_WaitAck();
	for(n=0;n<24;n++)
	{
		Send_Byte(OLED_GRAM[n][0]);
		I2C_WaitAck();
	}
	I2C_Stop();
}


