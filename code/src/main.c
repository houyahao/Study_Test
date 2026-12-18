#include "main.h"

/* ==================== 平台层变量(Bootloader通信,固定地址) ==================== */
unsigned char INT_Sta _at_ 0x2F;   /* 中断状态,Bootloader通信用 */

//code char *password = "GYSTEPROB"; /* 升级密码,需与上位机配置一致(8-16字节) */



/* ==================== 软件复位(进入Bootloader升级) ==================== */
void IAR_Soft_Rst_Option(void)
{
    PCON |= 0x20;            /* 软件复位 */
    while(1);
}

/* ==================== 主函数 ==================== */
void main(void)
{

    INT_Sta = 0x01;                  /* 平台层:通知Bootloader跳转APP */
    Delay_ms(10);                    /* 上电稳定延时 */

    /* ----- 平台层初始化 ----- */
    SYS_HRC_24M;                     /* 系统时钟:24MHz HRC */
    WDT_RST_1000MS;                  /* 看门狗初始化1000ms */
    WDT_OPEN;
    SysData_Init();
    I2CCPS = 20;                     /* I2C引脚选择空闲脚 */
    I2CDPS = 21;
    CLOSE_IIC;                       /* 关闭I2C */

    /* ----- 应用层初始化 ----- */
    IO_init();

	Delay_ms(100);

UartRevReset[3]=0;
    Timer0Init();                    /* 系统时基 */
    Timer1Init();
    UartInit(UART_INIT_RX);                      /* 串口升级接收 */
    Delay_ms(50);
		Adc_trimDo();
    Enable_ExInt();
    ChargeInit();
    
    #if Uartdebug
    /* 调试:上电打印一次 S=状态 E=故障码 C=剩余数量 F=前限位 R=后限位 K1=取货键 K2=补货键 L=激光(原始电平) */
    UartInit(UART_INIT_TX);
    uart_printf("\r\nBOOT");
    // uart_printf("\r\nBOOT S=%d E=%d C=%d F=%d R=%d K1=%d K2=%d L=%d",(uint)SysState,(uint)ErrCode,(uint)GoodsCnt,(uint)P05,(uint)P06,(uint)P16,(uint)P17,(uint)P20);
    UartInit(UART_INIT_RX);
    #endif

    while(1)
    {

        SystemTaskRun();


    }

}




