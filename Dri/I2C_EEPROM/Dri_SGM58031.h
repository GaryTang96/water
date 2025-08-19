#ifndef __DRI_I2C_EEPROM_H__
#define __DRI_I2C_EEPROM_H__

#include "gd32f10x.h"
#include <stdio.h>
#include "Com_Debug.h"



#define I2C_SPEED               400000U
#define I2C_PAGE_SIZE           8

#define I2CX0                   I2C0
#define I2CX                    I2CX0
#define RCU_GPIO_I2C            RCU_GPIOB
#define RCU_I2C                 RCU_I2C0
// 与重映射引脚一致
#define I2C0_SCL_PORT            GPIOB
#define I2C0_SDA_PORT            GPIOB
#define SGM58301_ALERT_Port      GPIOA
#define SGM58301_ALERT_PIN       GPIO_PIN_3
#define I2C0_SCL_PIN             GPIO_PIN_8
#define I2C0_SDA_PIN             GPIO_PIN_9
#define I2C_GND_ADDR             0x90
#define I2C_SGM58031_WR_ADDR        I2C_GND_ADDR // write addr 
#define I2C_SGM58031_RD_ADDR        (I2C_GND_ADDR|1) //* read addr 



#define  CONVERSION_REG   0X00
#define  CNFG_REG         0X01
#define  LOW_THRESH_REG   0X02
#define  HIGH_THRESH_REG  0X03
#define  CNFG1_REG        0X04
#define  CHIP_ID_REG      0X05
#define  EXT_REF_REG      0X06




// 运行状态或单次转换位
// 运行状态或单次转换启动此位确定设备的运行状态。 OS只能在掉电状态下写入，并且在转换正在进行时无效。
enum OS {
    No_effect = 0 ,          // 对于写入状态此值无效 对于对于读取状态：0=芯片正在执行转换
    Start_single_conversion // 开启一次单次转换  对于读取状态 芯片没有进行转换
};

// 输入多路复用器配置
// 这些位配置输入多路复用器
enum MUX {
    AIN0_AIN1 = 0 , // MUX选通的连接到PGA的引脚为AIN0和AIN1
    AIN0_AIN3 ,
    AIN1_AIN3 ,
    AIN2_AIN3 ,
    AIN0_GND ,
    AIN1_GND ,
    AIN2_GND ,
    AIN3_GND
};


// 可编程增益放大器配置
// 这些位设置可编程增益放大器的FSR
// 此参数表示ADC缩放的满量程范围。 请勿对器件的模拟输入施加超过VDD + 0.3 V的电压
enum PGA {
    Gain_2_3_6144V = 0 , // 增益为2/3，引脚最大输入电压为±6.144 +0.3V
    Gain_1_4096V ,       // 增益为1，引脚最大输入电压为±4.096 +0.3V
    Gain_2_2048V ,       // 增益为2，引脚最大输入电压为±2.048 +0.3V
    Gain_4_1024V ,       // 增益为4，引脚最大输入电压为±1.024 +0.3V
    Gain_8_0512V ,       // 增益为8，引脚最大输入电压为±0.512 +0.3V
    Gain_16_0256V ,      // 增益为16，引脚最大输入电压为±0.256 +0.3V
    Gain_16_0256V1 ,     // 增益为16，引脚最大输入电压为±0.256 +0.3V
    Gain_16_0256V2      // 增益为16，引脚最大输入电压为±0.256 +0.3V
};

// 设备运行模式
// 该位控制操作模式。
enum MODE {
    Continuous_conversion_mode = 0 , // 连续转换模式
    Single_shot_mode                // 单次模式或掉电状态
};

// 数据速率
// 这些位控制数据速率设置。
enum DR {
    Rate_8 = 0 , // 8 SPS
    Rate_16 ,    // 16 SPS
    Rate_32 ,    // 32 SPS
    Rate_64 ,    // 64 SPS
    Rate_128 ,   // 128 SPS
    Rate_250 ,   // 250 SPS
    Rate_475 ,   // 475 SPS
    Rate_860    // 860 SPS
};

// 比较器模式
// 该位配置比较器工作模式
enum COMP_MODE {
    Traditional_comparator = 0 , // 传统比较器
    Window_comparator           // 窗口比较器
};

// 比较器极性
// 该位控制ALERT / RDY引脚的极性
enum COMP_POL {
    Active_low = 0 , // 低电平有效
    Active_high     // 高电平有效
};

// 比较器锁存
// 该位控制ALERT / RDY引脚在置位后是锁存还是在转换后的阈值上限和下限范围内清零
enum COMP_LAT {
    Nonlatching = 0 , // 非锁存比较器
    Latching         // 锁存比较器
};

// 比较器队列和失能
// 这些位执行两个功能。 设置为11时，比较器禁用，ALERT / RDY引脚设置为高阻态。
// 当设置为任何其他值时，ALERT / RDY引脚和比较器功能被使能，
//并且设置值确定在断言ALERT / RDY引脚之前超过所需的上限或下限的连续转换次数
enum COMP_QUE {
    One = 0 , // 一次转换后断言
    Two ,     // 两次转换后断言
    Four ,    // 四次转换后断言
    Disable  // 禁用比较器并将ALERT / RDY引脚设置为高阻态
};



union SGM58031_CNFG_REG {
    uint16_t value;
    struct {
        uint8_t COMP_QUE : 2;
        uint8_t COMP_LAT : 1;
        uint8_t COMP_POL : 1;
        uint8_t COMP_MODE : 1;
        uint8_t DR : 3;
        uint8_t MODE : 1;
        uint8_t PGA : 3;
        uint8_t MUX : 3;
        uint8_t OS : 1;
    }SGM58031_CNFG;
};




/* initialize EEPROM address */
void Dri_IIC_init( void );

/* read data from the EEPROM use timeout function */
void Dri_IIC_buffer_read_timeout( uint8_t* p_buffer , uint8_t read_address , uint16_t number_of_byte );

/* write one byte to the EEPROM and use timeout function */
void Dri_IIC_buff_write_timeout( uint8_t* p_buffer , uint8_t write_address , uint16_t num_of_byte );

void Dri_SGM58031_Config_Register( void );


void i2c_bus_reset( void );

void i2c_config( void );



#endif
