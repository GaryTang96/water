#include "Dri_Relay.h"

/**
 * @brief 	 初始化继电器
 */
void Dri_Relay_Init( void ) {
    rcu_periph_clock_enable( RCU_RELAY );
    gpio_init( RCU_RELAY , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , RCU_RELAY_PIN );

}

/**
 * @brief 	 断开保护后续电路
 */
void Dri_Relay_Break_Protect( void ) {
    gpio_bit_reset( RCU_RELAY , RCU_RELAY_PIN );
}

/**
 * @brief 	 连接正常给后续电路供电
 */
void Dri_Relay_Normal_Work( void ) {
    gpio_bit_set( RCU_RELAY , RCU_RELAY_PIN );
}


