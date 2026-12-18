
#include "Led.h"





// /*
// ¿ÉÇÐ»»ÖÁ SOS Ä£Ê½£¨ 3 ¶Ì 3 ³¤ 3 ¶Ì:
// ÁÁ 200ms¡¢ Ãð200ms¡¢ ÁÁ 200ms¡¢ Ãð 200ms¡¢ ÁÁ 200ms¡¢ Ãð800ms¡¢ 
// ÁÁ 600ms¡¢ Ãð400ms¡¢ ÁÁ 600ms¡¢ Ãð 400ms¡¢ ÁÁ 600ms¡¢ Ãð800ms¡¢ 
// ÁÁ 200ms¡¢ Ãð200ms¡¢ ÁÁ 200ms¡¢ Ãð 200ms¡¢ ÁÁ 200ms¡¢ Ãð2000ms£¬ 
// Ñ­»·£© ¡£
// */
// static void LEDMode_SOS(void) //10msµ÷ÓÃ
// {
// 	#define  MS_200		20  //  
// 	#define  MS_400		40  //
// 	#define  MS_600		60  //
// 	#define  MS_800		80  //
// 	#define  MS_2000	200  //

// 	static bit state = 1;  //0£ºÃð  1£ºÁÁ
// 	static xdata uchar bigseg = 0;   
// 	static xdata uchar smallseg = 0;
// 	static xdata uchar cnt = 0;


// 	if(state)
// 	{
// 		LED_PIN = 1;
// 	}
// 	else
// 	{
// 		LED_PIN = 0;
// 	}
			
	
// 	switch (bigseg)
// 	{
// 	case  0:
// 		if(state)
// 		{
// 			if((++cnt >= MS_200)&&(smallseg < 3))
// 			{
// 				cnt = 0;
// 				state = 0;
// 				smallseg++;
// 			}
// 		}
// 		else
// 		{
// 			if(smallseg >= 3)  //Ï¨Ãð800ms
// 			{
// 				if(++cnt >= MS_800)
// 				{
// 					cnt = 0;
// 					state = 1;
// 					bigseg = 1;
// 				}
// 			}
// 			else  //Ï¨Ãð200ms
// 			{
// 				if(++cnt >= MS_200)
// 				{
// 					cnt = 0;
// 					state = 1;
// 				}
// 			}
// 		}
// 		break;
// 	case  1:
// 		if(state)
// 		{
// 			if((++cnt >= MS_600)&&(smallseg < 3))
// 			{
// 				cnt = 0;
// 				state = 0;
// 				smallseg++;
// 			}
// 		}
// 		else
// 		{
// 			if(smallseg >= 3)  //Ï¨Ãð800ms
// 			{
// 				if(++cnt >= MS_800)
// 				{
// 					cnt = 0;
// 					state = 1;
// 					bigseg = 2;
// 				}
// 			}
// 			else  //MS_400
// 			{
// 				if(++cnt >= MS_400)
// 				{
// 					cnt = 0;
// 					state = 1;
// 				}
// 			}
// 		}
// 		break;
// 	case  2:
// 		if(state)
// 		{
// 			if((++cnt >= MS_200)&&(smallseg < 3))
// 			{
// 				cnt = 0;
// 				state = 0;
// 				smallseg++;
// 			}
// 		}
// 		else
// 		{
// 			if(smallseg >= 3)  //Ï¨Ãð2000ms
// 			{
// 				if(++cnt >= MS_2000)
// 				{
// 					cnt = 0;
// 					state = 1;
// 					bigseg = 0;
// 				}
// 			}
// 			else  //MS_400
// 			{
// 				if(++cnt >= MS_200)
// 				{
// 					cnt = 0;
// 					state = 1;
// 				}
// 			}
// 		}
// 		break;
// 	default:
// 		break;
// 	}

// }

/*
¿ÉÇÐ»»ÖÁ SOS Ä£Ê½£¨ 3 ¶Ì 3 ³¤ 3 ¶Ì:
ÁÁ 200ms¡¢ Ãð200ms¡¢ ÁÁ 200ms¡¢ Ãð 200ms¡¢ ÁÁ 200ms¡¢ Ãð800ms¡¢ 
ÁÁ 600ms¡¢ Ãð400ms¡¢ ÁÁ 600ms¡¢ Ãð 400ms¡¢ ÁÁ 600ms¡¢ Ãð800ms¡¢ 
ÁÁ 200ms¡¢ Ãð200ms¡¢ ÁÁ 200ms¡¢ Ãð 200ms¡¢ ÁÁ 200ms¡¢ Ãð2000ms£¬ 
Ñ­»·£© ¡£
*/
static void LEDMode_SOS(void) //10msµ÷ÓÃ
{
	#define  MS_200		20  
	#define  MS_400		40  
	#define  MS_600		60  
	#define  MS_800		80  
	#define  MS_2000	200  

	static bit state = 1;  //0£ºÃð  1£ºÁÁ
	static xdata uchar bigseg = 0;   
	static xdata uchar smallseg = 0;
	static xdata uint cnt = 0;      // ¸ÄÎª uint£¬±ÜÃâÎ´À´À©Õ¹Ê±Òç³ö£¨Ô­ uchar ×î´ó255£¬MS_2000=200°²È«£¬µ«¸ÄÁË¸üÎÈ½¡£©

	if(state)
	{
		LIGHT_OPEN;
	}
	else
	{
		LIGHT_OFF;
	}
			
	switch (bigseg)
	{
	case  0:
		if(state)
		{
			if((++cnt >= MS_200) && (smallseg < 3))
			{
				cnt = 0;
				state = 0;
				smallseg++;
			}
		}
		else
		{
			if(smallseg >= 3)  // Ï¨Ãð800ms
			{
				if(++cnt >= MS_800)
				{
					cnt = 0;
					state = 1;
					bigseg = 1;
					smallseg = 0;  // ¡ï ÐÞ¸´£ºÇÐ»»´ó¶ÎÊ±ÖØÖÃÂö³å¼ÆÊý
				}
			}
			else  // Ï¨Ãð200ms
			{
				if(++cnt >= MS_200)
				{
					cnt = 0;
					state = 1;
				}
			}
		}
		break;
	case  1:
		if(state)
		{
			if((++cnt >= MS_600) && (smallseg < 3))
			{
				cnt = 0;
				state = 0;
				smallseg++;
			}
		}
		else
		{
			if(smallseg >= 3)  // Ï¨Ãð800ms
			{
				if(++cnt >= MS_800)
				{
					cnt = 0;
					state = 1;
					bigseg = 2;
					smallseg = 0;  // ¡ï ÐÞ¸´£ºÇÐ»»´ó¶ÎÊ±ÖØÖÃÂö³å¼ÆÊý
				}
			}
			else  // Ï¨Ãð400ms
			{
				if(++cnt >= MS_400)
				{
					cnt = 0;
					state = 1;
				}
			}
		}
		break;
	case  2:
		if(state)
		{
			if((++cnt >= MS_200) && (smallseg < 3))
			{
				cnt = 0;
				state = 0;
				smallseg++;
			}
		}
		else
		{
			if(smallseg >= 3)  // Ï¨Ãð2000ms£¬²¢ÖØÖÃÑ­»·
			{
				if(++cnt >= MS_2000)
				{
					cnt = 0;
					state = 1;
					bigseg = 0;
					smallseg = 0;  // ¡ï ÐÞ¸´£º»Øµ½ÆðÊ¼¶Î£¬ÖØÖÃÂö³å¼ÆÊý
				}
			}
			else  // Ï¨Ãð200ms
			{
				if(++cnt >= MS_200)
				{
					cnt = 0;
					state = 1;
				}
			}
		}
		break;
	default:
		break;
	}
}
/*
¾¯Ê¾ Ä£Ê½ÁÁ 200ms¡¢ Ãð200ms¡¢ 
*/
static void LEDMode_Warning(void) //10msµ÷ÓÃ
{

	static bit state = 1;  //0£ºÃð  1£ºÁÁ
	static uchar cnt = 0;
	if(state)
	{
		LIGHT_OPEN;
		if(++cnt >= 20)
		{
			cnt = 0;
			state = 0;
		}
	}
	else
	{
		LIGHT_OFF;
		if(++cnt >= 20)
		{
			cnt = 0;
			state = 1;
		}
	}
		
	
}


void LEDShow_Handle(void) //10msµ÷ÓÃ
{
	switch (stu_sysparm_info.LEDMode)
	{
	case LED_MODE_OFF:
		LIGHT_OFF;
		break;
	case LED_MODE_LIGHT:
		LIGHT_OPEN;
		break;
	case LED_MODE_WARNING:
		LEDMode_Warning();
		break;
	case LED_MODE_SOS:
		LEDMode_SOS();
		break;
	default:
		break;
	}




}


