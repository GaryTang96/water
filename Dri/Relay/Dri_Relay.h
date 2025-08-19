#ifndef __DRI_RELAY_H__
#define __DRI_RELAY_H__

#include "Com_Debug.h"



#define  RCU_RELAY      RCU_GPIOB
#define  RCU_RELAY_PIN  GPIO_PIN_14


void Dri_Relay_Init(void);

void Dri_Relay_Break_Protect( void );

void Dri_Relay_Normal_Work( void );

#endif
