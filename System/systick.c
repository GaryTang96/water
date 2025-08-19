#include "gd32f10x.h"
#include "systick.h"

volatile static uint32_t delay;


// void Timer_1_Systick_Init( void ) {
//     nvic_config();
//     timer_1_config();
//     systick_config();
// }


/**
    @brief      configure the TIMER1 interrupt
*/
// void nvic_config( void ) {
//     //  by Gary: 全部抢占
//     nvic_priority_group_set( NVIC_PRIGROUP_PRE4_SUB0 );
//     //  by Gary: 优先级为5
//     nvic_irq_enable( TIMER1_IRQn , 5 , 0 );
// }

/**
    \brief      configure the TIMER peripheral
*/
// void timer_1_config( void ) {

//     /* ----------------------------------------------------------------------------
//     TIMER1 Configuration:
//     TIMER1CLK = 72000000/7200 = 10 000 Hz
//     10 000hz/s  =>  1hz/0.0001s(0.1ms)(100us)
//     ---------------------------------------------------------------------------- */
//     timer_parameter_struct timer_initpara;

//     rcu_periph_clock_enable( RCU_TIMER1 );

//     timer_deinit( TIMER1 );
//     // initialize TIMER init parameter struct
//     timer_struct_para_init( &timer_initpara );
//     // TIMER1 configuration
//     timer_initpara.prescaler = (7200 - 1);
//     timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
//     timer_initpara.counterdirection = TIMER_COUNTER_UP;
//     timer_initpara.period = (1000 - 1);
//     timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
//     timer_init( TIMER1 , &timer_initpara );

//     timer_interrupt_flag_clear( TIMER1 , TIMER_INT_FLAG_UP );
//     timer_interrupt_enable( TIMER1 , TIMER_INT_UP );
//     timer_enable( TIMER1 );
// }

/*!
    \brief      configure systick
    \param[in]  none
    \param[out] none
    \retval     none
*/
void systick_config( void ) {
    /* setup systick timer for 1000Hz interrupts */
    if (SysTick_Config( SystemCoreClock / 1000U )) {
        /* capture error */
        while (1) {
        }
    }
    /* configure the systick handler priority */
    NVIC_SetPriority( SysTick_IRQn , 0x00U );
}

/*!
    \brief      delay a time in milliseconds
    \param[in]  count: count in milliseconds
    \param[out] none
    \retval     none
*/
void delay_1ms( uint32_t count ) {
    delay = count;

    while (0U != delay) {
    }
}


/*!
    \brief      delay decrement
    \param[in]  none
    \param[out] none
    \retval     none
*/
void delay_decrement( void ) {
    if (0U != delay) {
        delay--;
    }
}
