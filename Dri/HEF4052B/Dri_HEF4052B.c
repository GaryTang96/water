/**
 * Copyright (C), 2025 by GARY, All Rights Reserved.
 * @file 	 Dri_HEF4052B.c
 * @author 	 Gary (601782602@qq.com)
 * @date 	 2025-08-18 14:15:03
 * @brief 	 
 */
#include "Dri_HEF4052B.h"


#define  S1_L  gpio_bit_reset(S1_S2_PORT , S1_PIN)
#define  S1_H  gpio_bit_set(S1_S2_PORT , S1_PIN)
#define  S2_L  gpio_bit_reset(S1_S2_PORT , S2_PIN)
#define  S2_H  gpio_bit_set(S1_S2_PORT , S2_PIN)


/**
 * @brief 	 HEF4052B  初始化  双单机四掷模拟开关
 */
void Dri_HEF4052B_Init( void ) {

    rcu_periph_clock_enable( RCU_S1_S2 );

    gpio_init( S1_S2_PORT , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , (S1_PIN | S2_PIN) );

}

/**
 * @brief 	 s1---L   s2---L  nY0 -> nZ
 */
void Dri_HEF4052B_Set_YELLOW_BLACK_Out( void ) {
    delay_1ms(1);
    S1_L;
    S2_L;
    delay_1ms( 1 );
}
/**
 * @brief 	 s1---H   s2---L  nY1 -> nZ
 */
void Dri_HEF4052B_Set_GREEN_YELLOW_Out( void ) {
    delay_1ms( 1 );
    S1_H;
    S2_L;
    delay_1ms( 1 );
}
/**
 * @brief 	 s1---L   s2---H  nY2 -> nZ
 */
void Dri_HEF4052B_Set_RED_GREEN_Out( void ) {
    delay_1ms( 1 );
    S1_L;
    S2_H;
    delay_1ms( 1 );
}
/**
 * @brief 	 s1---H   s2---H  nY3 -> nZ
 */
void Dri_HEF4052B_Set_1Y3_2Y3_Out( void ) {
    delay_1ms( 1 );
    S1_H;
    S2_H;
    delay_1ms( 1 );
}

