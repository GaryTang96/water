#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>
#include "gd32f10x.h"
#include <stdio.h>
#include "gd32f10x_eval.h"
#include "Com_Debug.h"


void Timer_1_Systick_Init( void );


/* configure the TIMER peripheral */
void timer_1_config( void );
/* configure the TIMER1 interrupt */
void nvic_config( void );

/* configure systick */
void systick_config(void);
/* delay a time in milliseconds */
void delay_1ms( uint32_t count );

void delay_1s( uint32_t count );
/* delay decrement */
void delay_decrement(void);





#endif /* SYSTICK_H */
