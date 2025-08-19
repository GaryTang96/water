#ifndef __DRI_74HC4066D653_H__
#define __DRI_74HC4066D653_H__

#include "gd32f10x_gpio.h"


#define RCU_E1_E2_E4  RCU_GPIOB
#define RCU_E3        RCU_GPIOA

#define E1_E2_E4_PORT  GPIOB
#define E3_PORT        GPIOA

#define E1_PIN         GPIO_PIN_4
#define E2_PIN         GPIO_PIN_3
#define E3_PIN         GPIO_PIN_15
#define E4_PIN         GPIO_PIN_5



void Dri_74HC4066D653_Init(void);

void Dri_74HC4066D653_Set_RED( bit_status state );
void Dri_74HC4066D653_Set_YELLOW( bit_status state );

void Dri_74HC4066D653_Set_BLACK_To_Resistor( bit_status state );
void Dri_74HC4066D653_Set_GREEN_To_Resistor( bit_status state );

void Dri_74HC4066D653_Disable_All_Switch( void );

#endif
