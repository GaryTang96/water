#include "Com_Timer.h"

/**
    \brief      configure the TIMER1 interrupt
    \param[in]  none
    \param[out] none
    \retval     none
*/
void Com_nvic_config( void ) {
    //  by Gary: 全部抢占
    nvic_priority_group_set( NVIC_PRIGROUP_PRE4_SUB0 );
    //  by Gary: 优先级为5
    nvic_irq_enable( TIMER1_IRQn , 5 , 0 );
}

/**
    \brief      configure the TIMER peripheral
    \param[in]  none
    \param[out] none
    \retval     none
*/
void Com_timer_config( void ) {
    
    /* ----------------------------------------------------------------------------
    TIMER1 Configuration:
    TIMER1CLK = 72000000/72 = 1000 000 Hz
    1 000 000hz/s  =>  1hz/0.001ms(1us)
    ---------------------------------------------------------------------------- */
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable( RCU_TIMER1 );

    timer_deinit( TIMER1 );
    /* initialize TIMER init parameter struct */
    timer_struct_para_init( &timer_initpara );
    /* TIMER1 configuration */
    timer_initpara.prescaler = (7200 - 1);
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = (1000 - 1);
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_init( TIMER1 , &timer_initpara );

    timer_interrupt_flag_clear( TIMER1 , TIMER_INT_FLAG_UP );
    timer_interrupt_enable( TIMER1 , TIMER_INT_UP );
    timer_enable( TIMER1 );
}
