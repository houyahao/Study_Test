#ifndef  _STORE_H
#define  _STORE_H 1
#include "Includes.h"

/* ==================== NVR存储定义 ====================
* 剩余数量存储在NVR2扇区(0x200,512字节):
*   偏移0: 数量值(0-99)
*   偏移1: 数量值取反(校验用)
*=========================================================*/
#define CNT_NVR_ADDR     NVR2_START_ADDR   /* 数量存储扇区地址 */

/* ==================== 函数声明 ==================== */
//extern void StoreInit(void);         /* 上电读取数量,数据异常则置0 */
//extern void StoreCntSave(uchar cnt); /* 保存数量到NVR(擦除后写入) */

#endif
