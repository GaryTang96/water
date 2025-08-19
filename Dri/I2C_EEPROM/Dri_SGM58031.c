/**
 * Copyright (C), 2025 by GARY, All Rights Reserved.
 * @file 	 Dri_I2C_EEPROM.c
 * @author 	 Gary (601782602@qq.com)
 * @date 	 2025-08-14 14:23:28
 * @brief
 */
#include "Dri_SGM58031.h"

#define I2C_TIME_OUT             (uint16_t)(6666)


static uint16_t timeout = 0;

uint32_t testcnt = 0;

union SGM58031_CNFG_REG  sgm58031_cnfg_reg;



/**
 * @brief 	 initialize peripherals used by the I2C EEPROM driver
 */
void Dri_IIC_init( void ) {
    //  by Gary: GPIO和i2c初始化
    i2c_config();
}


/**
 * @brief 	 i2c start singnal
 */
static void Dri_IIC_Start( void ) {
    // debug_Println( "start 11  testcnt %d",testcnt );
    while (i2c_flag_get( I2CX , I2C_FLAG_I2CBSY ) && (timeout < I2C_TIME_OUT)) {
        // debug_Println( "start 22" );
        timeout++;
    }
    if (timeout < I2C_TIME_OUT) {
        timeout = 0;
    } else {
        timeout = 0;
        debug_Println( "i2c bus is busy in READ!" );
    }
    // debug_Println( "start 33" );
    i2c_start_on_bus( I2CX );
    while (!i2c_flag_get( I2C0 , I2C_FLAG_SBSEND ) && (timeout < I2C_TIME_OUT)) {
        timeout++;
    }
    if (timeout < I2C_TIME_OUT) {
        timeout = 0;
    } else {
        timeout = 0;
        debug_Println( "i2c master Start timeout!" );
    }
    // debug_Println( "start 44" );

}
/**
 * @brief 	 i2c stop singnal
 */
static void Dri_IIC_Stop( void ) {
    i2c_stop_on_bus( I2C0 );
    while ((I2C_CTL0( I2C0 ) & I2C_CTL0_STOP) && (timeout < I2C_TIME_OUT)) {
        timeout++;
    }
    if (timeout < I2C_TIME_OUT) {
        timeout = 0;
    } else {
        debug_Println( "i2c master sends stop signal timeout in WRITE! testcnt = %d" , testcnt );
        timeout = 0;
    }
    // debug_Println( "i2c_stop_on_bus end  testcnt = %d" , testcnt );
    // testcnt++;
}
static void Dri_IIC_Master_Addressing( uint32_t slave_ddr , uint32_t trandirection ) {
    i2c_master_addressing( I2CX , slave_ddr , trandirection );
    // i2c_ack_config( I2CX , I2C_ACK_DISABLE );
    while ((!i2c_flag_get( I2CX , I2C_FLAG_ADDSEND )) && (timeout < I2C_TIME_OUT)) {
        timeout++;
    }
    if (timeout < I2C_TIME_OUT) {
        timeout = 0;
    } else {
        timeout = 0;
        debug_Println( "i2c master clears address flag timeout in READ!" );
    }
    i2c_flag_clear( I2CX , I2C_FLAG_ADDSEND );
    //  by Gary: slave addr  end
}
/**
 * @brief 	 传输一个字节
 * @param 	 byte 可以是 addr or data
 * @param 	 p_buffer 哪一个IIC
 */
static void Dri_IIC_Transmit_One_Byte( uint8_t byte ) {
    // wait until BTC bit is set
    while ((!i2c_flag_get( I2CX0 , I2C_FLAG_TBE )) && (timeout < I2C_TIME_OUT)) {
        timeout++;
    }
    if (timeout < I2C_TIME_OUT) {
        // send the EEPROM's internal address to write to : only one byte address
        i2c_data_transmit( I2C0 , byte );
        // debug_Println( "byte = %#x" , byte );
        timeout = 0;
    } else {
        timeout = 0;
        debug_Println( "i2c master sends data timeout in WRITE BYTE!" );
    }
    delay_1ms(10);
}

/**
 * @brief 	 read data from the EEPROM
 * @param 	 p_buffer: pointer to the buffer that receives the data read from the EEPROM
 * @param 	 read_address: EEPROM's internal address to start reading from
 * @param 	 number_of_byte: number of bytes to reads from the EEPROM
 * @return 	 none
 */
void Dri_IIC_buffer_read_timeout( uint8_t* p_buffer , uint8_t read_address , uint16_t number_of_byte ) {

    //  by Gary: #1 start
    Dri_IIC_Start();
   
    //  by Gary: frame1  slave addr  start
    // debug_Println( "Dri_IIC_Master_Addressing  testcnt = %d" , testcnt );testcnt++;
  
  
    //  by Gary: frame2  read addr get
    Dri_IIC_Master_Addressing( I2C_SGM58031_WR_ADDR , I2C_TRANSMITTER );
    Dri_IIC_Transmit_One_Byte( read_address );
    //  by Gary: #2  read addr get end

    //  by Gary: first stop start
    testcnt=135;
    Dri_IIC_Stop();
    //  by Gary: first stop end


    //  by Gary: frame3   sencond  START singnal  
    Dri_IIC_Start();
    //  by Gary: sencond  START  end


    Dri_IIC_Master_Addressing( I2C_SGM58031_WR_ADDR , I2C_RECEIVER );
    i2c_ack_config( I2C0 , I2C_ACK_DISABLE );
    //  by Gary: frame3   end
    // debug_Println( "frame3   end  testcnt = %d" , testcnt );testcnt++;


    //  by Gary: frame4 
    while (number_of_byte) {
        timeout++;
        if (2 == number_of_byte) {
            while (!i2c_flag_get( I2CX , I2C_FLAG_BTC ));
        }
        if (i2c_flag_get( I2CX , I2C_FLAG_RBNE )) {
            *p_buffer = i2c_data_receive( I2CX );
            p_buffer++;
            number_of_byte--;
            timeout = 0;
        }
        if (timeout < I2C_TIME_OUT) {
            timeout = 0;
        } else {
            timeout = 0;
            debug_Println( "i2c master sends data timeout in READ!" );
        }
    }
    //  by Gary: frame 4 end


    //  by Gary: first stop start
    testcnt=174;
    Dri_IIC_Stop();
    //  by Gary: first stop end
}


/**
 * @brief 	 write bytes to the EEPROM and use timeout function
 * @param 	 p_buffer p_buffer: pointer to the buffer containing the data to be written to the EEPROM
 * @param 	 write_address write_address: EEPROM's internal address to write to
 * @param 	 num_of_byte
 * @return 	 uint8_t
 */
void Dri_IIC_buff_write_timeout( uint8_t* p_buffer , uint8_t write_address , uint16_t num_of_byte ) {
    // enable acknowledge
    i2c_ack_config( I2CX0 , I2C_ACK_ENABLE );
    Dri_IIC_Start();

    Dri_IIC_Master_Addressing( I2C_SGM58031_WR_ADDR , I2C_TRANSMITTER );

    Dri_IIC_Transmit_One_Byte( write_address );

    //  by Gary: 等待地址传出完成
    for (uint16_t i = 0; i < num_of_byte; i++) {
        Dri_IIC_Transmit_One_Byte( p_buffer[i] );
    }
testcnt=200;
    Dri_IIC_Stop();

}

/*!
    \brief      configure the GPIO ports
    \param[in]  none
    \param[out] none
    \retval     none
*/
void i2c_config( void ) {

    rcu_periph_clock_enable( RCU_GPIOB );
    /* enable I2C clock */
    rcu_periph_clock_enable( RCU_I2C0 );
    /* 1. 使能AFIO时钟 - 重映射必需 */
    rcu_periph_clock_enable( RCU_AF ); // 新增：AFIO时钟

    i2c_deinit( I2C0 );

    /* 2. 启用I2C0引脚重映射 */
    gpio_pin_remap_config( GPIO_I2C0_REMAP , ENABLE ); // 新增：重映射使能


    /* 3. 配置PB8/PB9为I2C功能（开漏输出） */
    gpio_init( GPIOB , GPIO_MODE_AF_OD , GPIO_OSPEED_50MHZ , (GPIO_PIN_8 | GPIO_PIN_9) );

    /* configure I2C clock */
    i2c_clock_config( I2C0 , I2C_SPEED , I2C_DTCY_2 );
    /* configure I2C address */
    i2c_mode_addr_config( I2C0 , I2C_I2CMODE_ENABLE , I2C_ADDFORMAT_7BITS , I2C_SGM58031_WR_ADDR );
    /* enable acknowledge */
    i2c_ack_config( I2C0 , I2C_ACK_ENABLE );
    /* enable I2CX0 */

    i2c_enable( I2C0 );
    i2c_ackpos_config( I2C0 , I2C_ACKPOS_NEXT );


    //初始化ALERT 引脚
    gpio_init( SGM58301_ALERT_Port , GPIO_MODE_IPU , GPIO_OSPEED_50MHZ , SGM58301_ALERT_PIN );



    // 配置内部通道寄存器
    Dri_SGM58031_Config_Register();
    // 内部指针寄存器 --> A/D转换结果寄存器。

    Dri_IIC_Start();
    Dri_IIC_Master_Addressing( I2C_SGM58031_WR_ADDR , I2C_TRANSMITTER );
    Dri_IIC_Transmit_One_Byte( CONVERSION_REG );
    Dri_IIC_Stop();
}
/**
 * @brief 	 配置运转模式
 */
void Dri_SGM58031_Config_Register( void ) {

    sgm58031_cnfg_reg.SGM58031_CNFG.COMP_QUE = Four;
    sgm58031_cnfg_reg.SGM58031_CNFG.COMP_LAT = Nonlatching; //比较器锁存
    sgm58031_cnfg_reg.SGM58031_CNFG.COMP_POL = Active_low;//比较器极性
    sgm58031_cnfg_reg.SGM58031_CNFG.COMP_MODE = Traditional_comparator;//比较器模式
    sgm58031_cnfg_reg.SGM58031_CNFG.DR = Rate_860; //数据速率
    sgm58031_cnfg_reg.SGM58031_CNFG.MODE = Continuous_conversion_mode;
    sgm58031_cnfg_reg.SGM58031_CNFG.PGA = Gain_1_4096V;
    sgm58031_cnfg_reg.SGM58031_CNFG.MUX = AIN0_GND;
    sgm58031_cnfg_reg.SGM58031_CNFG.OS = Start_single_conversion;
    debug_Println( " SGM58301Config = %#X" , sgm58031_cnfg_reg.value );

    uint8_t data[2] = { 0 };
    data[0] = sgm58031_cnfg_reg.value >> 8;
    data[1] = sgm58031_cnfg_reg.value;
    Dri_IIC_buff_write_timeout( data , CNFG_REG , 2 );
    data[0] = 0;
    data[1] = 0;

    // IIC_new_read( data , CNFG_REG , 2 );
    Dri_IIC_buffer_read_timeout( data , CNFG_REG , 2 );
    uint16_t temp = 0;
    temp = ((data[0] << 8) | data[1]);
    debug_Println( "ConfigRegister = %#X" , temp );
}
/*!
    \brief      reset i2c bus
    \param[in]  none
    \param[out] none
    \retval     none
*/
void i2c_bus_reset( void ) {
    i2c_deinit( I2CX0 );
    /* configure SDA/SCL for GPIO */
    GPIO_BC( I2C0_SCL_PORT ) |= I2C0_SCL_PIN;
    GPIO_BC( I2C0_SDA_PORT ) |= I2C0_SDA_PIN;
    gpio_init( I2C0_SCL_PORT , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , I2C0_SCL_PIN );
    gpio_init( I2C0_SDA_PORT , GPIO_MODE_OUT_PP , GPIO_OSPEED_50MHZ , I2C0_SDA_PIN );
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    GPIO_BOP( I2C0_SCL_PORT ) |= I2C0_SCL_PIN;
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    GPIO_BOP( I2C0_SDA_PORT ) |= I2C0_SDA_PIN;
    /* connect I2C_SCL_PIN to I2C_SCL */
    /* connect I2C_SDA_PIN to I2C_SDA */
    gpio_init( I2C0_SCL_PORT , GPIO_MODE_AF_OD , GPIO_OSPEED_50MHZ , I2C0_SCL_PIN );
    gpio_init( I2C0_SDA_PORT , GPIO_MODE_AF_OD , GPIO_OSPEED_50MHZ , I2C0_SDA_PIN );
    /* configure the I2CX0 interface */
    i2c_config();
}
