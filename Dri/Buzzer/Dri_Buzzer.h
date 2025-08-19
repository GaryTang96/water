#ifndef __DRI_BUZZER_H__
#define __DRI_BUZZER_H__

#include "gd32f10x.h" 
#include "systick.h"
#include "Com_Debug.h"
#include "Com_Config.h"

extern uint8_t buzzer_flag;


void Dri_Buzzer_Init( void );

void Dri_Buzzer_Start( uint8_t buzzer_flag );


#endif
