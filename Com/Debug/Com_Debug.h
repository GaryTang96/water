#ifndef __DEBUG_PRINTLN_H__
#define __DEBUG_PRINTLN_H__
#include "string.h"
#include "stdio.h"
#include "systick.h"
#include "gd32f10x.h"
#include "gd32f10x_gpio.h"
#include "gd32f10x_usart.h"

#ifndef DEBUG
#define DEBUG

#define FILE_NAME  strrchr(__FILE__,'\\') ? strrchr(__FILE__,'\\')+1  :  __FILE__

#define debug_Println(format, ... )   printf("[%s %d]: " format "\r\n",FILE_NAME,__LINE__, ##__VA_ARGS__)


void USART_Init( void );

#endif


#endif
