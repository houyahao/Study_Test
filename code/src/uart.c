#include "uart.h"
#include <stdarg.h> 
/* ==================== 全局变量 ==================== */
xdata uchar UartRevReset[13];          /* 升级命令接收缓存 */
xdata uchar UartRevCnt1 = 0;           /* 接收计数 */
xdata uchar UartTimeOutCnt1 = 0;       /* 接收超时计数 */

/* ==================== 串口初始化 ====================
* 功能: P02配置为UART接收功能,波特率100000,
*       用于接收上位机升级命令(进入Bootloader)
*=========================================================*/
void UartInit(bit mode)//串口初始化状态,调试串口
{
		 /* P02配置为UART功能 */
    //(*(unsigned char volatile xdata *)(0x8000 + UART_PIN)) = UART_PIN_FUNC;  
     P02_FUN_UART;
     P02_FUN_UP_UART;		
    /* 波特率: 27MHz / 27 / 10 = 100000 */
    S1CFG = 0x60;
    S1CFG |= (BPS_100000_DIV & 0x1F);
    UART1_MODE1;
    S1RELL = BPS_100000_CNT;
    S1RELH = BPS_100000_CNT >> 8;
    

    /* 设置模式 */
    if(mode == UART_INIT_TX)
		{
			S1TPS = UART_PIN;
      S1RPS = 20;
			S1CON &= ~0x10;//接收使能关闭
			INT2 = 0;//调试发送模式关闭串口中断,避免TI标志反复触发中断拖慢发送
        //S1CFG |= 0x60;
		}
    else
		{
			S1TPS = 20;
      S1RPS = UART_PIN;
			S1CON |= 0x10;
        //S1CFG |= 0x20;
		}
			//EA = 1;								//使能总中断
		if(mode) INT_UART;/* 仅接收模式使能串口中断(升级帧接收) */
	
}
void uartTxByte(uchar byte_data)
{
  xdata uint timeoutcnt1=0;
	
	 S1BUF = byte_data;
   
	while(!(S1CON&0x02))
	{
		timeoutcnt1++;
		if(timeoutcnt1>10000)
		{
			WDT_OPEN;
			break;
		}
	}
	S1CON &= 0xFD;
	//RI=0;
}
#if Uartdebug 
// 发送字符串
void SendStr(char *s)
{
    while(*s) uartTxByte(*s++);
}

// 发送数字（支持%d）
void SendNum(int num)
{
    xdata char buf[10];
    xdata int i=9;
    buf[i]='\0';
    if(num<0){ uartTxByte('-'); num=-num; }
    do{ buf[--i] = num%10 + '0'; }while(num/=10);
    SendStr(&buf[i]);
}

// 发送十六进制（支持%x %X）
void SendHex(unsigned char hex)
{
    xdata unsigned char h = hex >> 4;
    xdata unsigned char l = hex & 0x0F;
    uartTxByte(h>9 ? h+'A'-10 : h+'0');
    uartTxByte(l>9 ? l+'A'-10 : l+'0');
}

// ==============================
// 关键：兼容 printf 格式的函数
// ==============================
void uart_printf(char *fmt, ...)
{
    xdata va_list ap;
    va_start(ap, fmt);

    while(*fmt)
    {
        if(*fmt == '%')
        {
            fmt++;
            switch(*fmt)
            {
                case 'c': uartTxByte(va_arg(ap, char)); break;
                case 's': SendStr(va_arg(ap, char*)); break;
                case 'd': SendNum(va_arg(ap, int)); break;
                case 'x': case 'X': SendHex(va_arg(ap, unsigned char)); break;
                default: uartTxByte(*fmt); break;
            }
        }
        else
        {
            uartTxByte(*fmt);
        }
        fmt++;
    }
    va_end(ap);
}
#endif
/* ==================== UART中断服务函数 ====================
* 功能: 接收上位机数据到UartRevReset缓存,
*       主循环中检测升级命令(AA 55 .. 93)后软件复位进Bootloader
*=========================================================*/
void UART2_Rpt(void) interrupt 4
{
    if(S1CON & 0x01)                   /* 接收中断标志 */
    {
        S1CON &= 0xfe;                 /* 清除接收中断标志位 */
        if(UartRevCnt1 < 13)
        {
            UartRevReset[UartRevCnt1] = S1BUF;
            UartRevCnt1++;
        }
        UartTimeOutCnt1 = 0;           /* 收到数据重置超时 */
    }
}
