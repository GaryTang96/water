#ifndef __DRI_HEF4052B_H__
#define __DRI_HEF4052B_H__

#include "gd32f10x_gpio.h"
#include "Com_Debug.h"
#include "systick.h"

#define  RCU_S1_S2   RCU_GPIOB
#define  S1_S2_PORT  GPIOB
#define  S1_PIN      GPIO_PIN_6
#define  S2_PIN      GPIO_PIN_7


void Dri_HEF4052B_Init( void );

void Dri_HEF4052B_Switch_Channel( void );


/**
 * @brief 	 s1---L   s2---L  nY0 -> nZ
 */
void Dri_HEF4052B_Set_YELLOW_BLACK_Out( void );
/**
 * @brief 	 s1---H   s2---L  nY1 -> nZ
 */
void Dri_HEF4052B_Set_GREEN_YELLOW_Out( void );
/**
 * @brief 	 s1---L   s2---H  nY2 -> nZ
 */
void Dri_HEF4052B_Set_RED_GREEN_Out( void );
/**
 * @brief 	 s1---H   s2---H  nY3 -> nZ
 */
void Dri_HEF4052B_Set_1Y3_2Y3_Out( void );

#endif
