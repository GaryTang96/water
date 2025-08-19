/**
 * Copyright (C), 2025 by GARY, All Rights Reserved.
 * @file 	 Dri_Buzzer.c
 * @author 	 Gary (601782602@qq.com)
 * @date 	 2025-08-10 21:31:04
 */
#include "Dri_Buzzer.h"

 // 添加全局控制变量
uint8_t buzzer_flag = 0;

/**
 * @brief 	 初始化
 */
void Dri_Buzzer_Init( void ) {
    //开启GPIOB的时钟   使用各个外设前必须开启时钟，否则对外设的操作无效
    rcu_periph_clock_enable( RCU_GPIOB );
    //GPIO初始化   赋值为推挽输出模式  赋值为50MHz   赋值为第4号引脚
    gpio_init( GPIOA , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , GPIO_PIN_4 );
    // 初始状态关闭蜂鸣器
    gpio_bit_reset( GPIOA , GPIO_PIN_4 );
}


/**
 * @brief   启动蜂鸣器
 * @param   warningLevel 频率级别（值越大频率越低）
 */
void Dri_Buzzer_Start( uint8_t buzzer_flag ) {

    while (buzzer_flag) {
        gpio_bit_reset( GPIOA , GPIO_PIN_4 );
        delay_1ms( 1 );
        gpio_bit_set( GPIOA , GPIO_PIN_4 );
        delay_1ms( 1 );
    }

}

