#include "Store.h"

/* ==================== NVR擦除扇区 ====================
* 功能: 擦除NVR指定扇区(512字节)
* 参数: sectorAddr: 扇区起始地址
*=========================================================*/
static void NVR_EraseSector(INT16U sectorAddr)
{
    FSFLG = NVR_UNLOCK;                     /* NVR解锁 */
    FSPTSL = (sectorAddr & 0xFF);           /* 地址低8位 */
    FSPTSH = ((sectorAddr >> 8) & 0xFF);    /* 地址高8位 */
    FSCMD = NVR_ERASE;                      /* 擦除命令 */
    FSFLG = NVR_LOCK;                       /* 锁定NVR */
}

/* ==================== NVR写入多个字节 ====================
* 功能: 向NVR写入多个字节数据
* 参数: buf: 数据缓冲区指针  addr: 写入起始地址  len: 字节数
*=========================================================*/
static void NVR_WriteBytes(INT8U *buf, INT16U addr, INT16U len)
{
    INT16U i;

    FSFLG = NVR_UNLOCK;                     /* NVR解锁 */
    FSCMD = NVR_WRITE;                      /* 写命令 */

    for(i = 0; i < len; i++)
    {
        FSPTSL = (addr & 0xFF);             /* 地址低8位 */
        FSPTSH = ((addr >> 8) & 0xFF);      /* 地址高8位 */
        addr++;
        FSDAT = buf[i];                     /* 写入数据 */
    }

    FSFLG = NVR_LOCK;                       /* NVR锁定 */
}

/* ==================== NVR读取多个字节 ====================
* 功能: 从NVR读取多个字节数据
* 参数: buf: 读取数据缓冲区指针  addr: 读取起始地址  len: 字节数
*=========================================================*/
static void NVR_ReadBytes(INT8U *buf, INT16U addr, INT16U len)
{
    INT16U i;

    FSCMD = NVR_READ;                       /* 读命令 */

    for(i = 0; i < len; i++)
    {
        FSPTSL = (addr & 0xFF);             /* 地址低8位 */
        FSPTSH = ((addr >> 8) & 0xFF);      /* 地址高8位 */
        addr++;
        buf[i] = FSDAT;                     /* 读取数据 */
    }
}

/* ==================== 保存数量到NVR ====================
* 功能: 擦除NVR2扇区后写入数量值及其取反校验值,
*       上电时用于校验数据有效性
* 参数: cnt: 剩余数量(0-99)
* 说明: 数量发生变化时调用(取货按键按下/补货完成)
*=========================================================*/
void StoreCntSave(uchar cnt)
{
    uchar buf[2];

    buf[0] = cnt;                   /* 数量值 */
    buf[1] = ~cnt;                  /* 取反校验值 */

    EA = 0;                         /* 关中断,防止擦写过程被打断 */
    NVR_EraseSector(CNT_NVR_ADDR);  /* 擦除扇区 */
    Delay_ms(5);                    /* 等待擦除完成 */
    NVR_WriteBytes(buf, CNT_NVR_ADDR, 2);
    EA = 1;                         /* 开中断 */
}

///* ==================== 上电初始化数量 ====================
//* 功能: 从NVR读出数量并校验(数量值与取反值一致且不大于99),
//*       校验通过则恢复数量,否则数量置0并写入默认值
//*=========================================================*/
//void StoreInit(void)
//{
//    uchar buf[2];

//    EA = 0;                         /* 关中断 */
//    NVR_ReadBytes(buf, CNT_NVR_ADDR, 2);
//    EA = 1;                         /* 开中断 */

//    if((buf[0] ^ buf[1]) == 0xFF && buf[0] <= GOODS_MAX)
//    {
//        GoodsCnt = buf[0];          /* 校验通过,恢复数量 */
//    }
//    else
//    {
//        GoodsCnt = 0;               /* 数据异常,数量置0 */
//        StoreCntSave(0);            /* 写入默认值 */
//    }
//}
