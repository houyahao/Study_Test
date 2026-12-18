#ifndef __DECODE_H__

#define __DECODE_H__

/**
	* @brief  解密接口
  * @param  psw：字符密码
						length: 长度（8-16位)
  * @retval 0: FAIL, 1: PASS
	*/
extern char chip_decode(char *psw, char length);

#endif