/**
 * Copyright (C), 2025 by GARY, All Rights Reserved.
 * @file 	 Dri_74HC4066D653.c
 * @author 	 Gary (601782602@qq.com)
 * @date 	 2025-08-18 14:14:51
 * @brief 	 
 */
#include "Dri_74HC4066D653.h"


/**
 * @brief 	 初始化
 */
void Dri_74HC4066D653_Init( void ) {
    rcu_periph_clock_enable( RCU_E1_E2_E4 );
    rcu_periph_clock_enable( RCU_E3 );
    rcu_periph_clock_enable( RCU_AF ); // 新增：AFIO时钟

    gpio_pin_remap_config( GPIO_SWJ_SWDPENABLE_REMAP , ENABLE );

    gpio_init( E1_E2_E4_PORT , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , (E1_PIN | E2_PIN | E4_PIN) );
    gpio_init( E3_PORT , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , E3_PIN );

}

/**
 * @brief 	 PB4 1E
 * @param 	 state
 */
void Dri_74HC4066D653_Set_RED( bit_status state ) {
    gpio_bit_write( E1_E2_E4_PORT , E1_PIN , state );
}

/**
 * @brief 	 PB3  2E
 * @param 	 state
 */
void Dri_74HC4066D653_Set_YELLOW( bit_status state ) {
    gpio_bit_write( E1_E2_E4_PORT , E2_PIN , state );
}

/**
 * @brief 	 PB5  4E
 * @param 	 state
 */
void Dri_74HC4066D653_Set_BLACK_To_Resistor( bit_status state ) {
    gpio_bit_write( E1_E2_E4_PORT , E4_PIN , state );
}

/**
 * @brief 	 PA15 = set -> ENABLE    3E
 * @param 	 state
 */
void Dri_74HC4066D653_Set_GREEN_To_Resistor( bit_status state ) {
    gpio_bit_write( E3_PORT , E3_PIN , state );
}

/**
 * @brief 	 关闭所有使能
 * @param 	 state
 */
void Dri_74HC4066D653_Disable_All_Switch( void ) {
    gpio_bit_reset( E1_E2_E4_PORT , (E1_PIN | E2_PIN | E4_PIN) );
    gpio_bit_reset( E3_PORT , E3_PIN );
}
