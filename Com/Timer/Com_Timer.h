#ifndef __COM_TIMER_H__
#define __COM_TIMER_H__


#include "gd32f10x.h"
#include <stdio.h>
#include "gd32f10x_eval.h"
#include "Com_Debug.h"


/* configure the TIMER peripheral */
void Com_timer_config( void );
/* configure the TIMER1 interrupt */
void Com_nvic_config( void );

#endif
