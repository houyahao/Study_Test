#ifndef  _uart_H
#define  _uart_H 1
#include "Includes.h"

/* ==================== 串口升级参数(平台配置) ====================
* P02为UART升级引脚,波特率100000: 24MHz / 24 / 10 = 100000
*=========================================================*/
#define Uartdebug       0
#define UART_INIT_RX   1
#define UART_INIT_TX   0
#define BPS_100000_DIV      24
#define BPS_100000_CNT      (1024 - 10)
#define UART_PIN            P02F_O        /* P02 */
// #define UART_PIN_FUNC       0X05        /* UART功能 */

/* ==================== 全局变量 ==================== */
extern xdata uchar UartRevReset[13];   /* 升级命令接收缓存 */
extern xdata uchar UartRevCnt1;        /* 接收计数 */
extern xdata uchar UartTimeOutCnt1;    /* 接收超时计数 */

/* ==================== 函数声明 ==================== */
extern void UartInit(bit mode);            /* 串口初始化(接收模式) */
extern void uart_printf(char *fmt, ...);
extern void uartTxByte(uchar byte_data);



#endif
