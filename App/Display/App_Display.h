#ifndef __APP_DISPLAY_H__
#define __APP_DISPLAY_H__

#include "OLED.h"


/**
 * @brief 	 显示器初始化
 */
void App_Display_Init(void);

/**
 * @brief 	 OLED显示数字（十进制，正数）
 * @param 	 Line 起始行位置，范围：1-4
 * @param 	 Column 起始列位置，范围：1-16
 * @param 	 Number 要显示的数字，范围：0-4294967295
 * @param 	 Length 要显示数字的长度，范围：1-10
 */
void App_Display_ShowUnsignedNumber( uint8_t Line , uint8_t Column , uint32_t Number , uint8_t Length );

/**
  * @brief  OLED显示数字（十进制，带符号数）
  * @param  Line 起始行位置，范围：1-4
  * @param  Column 起始列位置，范围：1-16
  * @param  Number 要显示的数字，范围：-2147483648~2147483647
  * @param  Length 要显示数字的长度，范围：1-10
  */
void App_Display_ShowSignedNumber( uint8_t Line , uint8_t Column , int32_t Number , uint8_t Length );

/**
  * @brief  OLED显示一个字符
  * @param  Line 行位置，范围：1-4
  * @param  Column 列位置，范围：1-16
  * @param  Char 要显示的一个字符，范围：ASCII可见字符
  */
void App_Display_ShowChar( uint8_t Line , uint8_t Column , char Char );


#endif
