#include "main.h"
#include "Com_Debug.h"
#include "OLED.h"
#include "Dri_Buzzer.h"
#include "Dri_SGM58031.h"
#include "systick.h"
//#include "sgm58031.h"
#include "Dri_74HC4066D653.h"
#include "Dri_HEF4052B.h"



double vArr[10] = { 1,2,3,4,5,6,7,8,9,10 };
int main( void ) {
    /* configure systick */
    // Timer_1_Systick_Init();
    systick_config();
    USART_Init();

    Dri_Buzzer_Init();

    Dri_IIC_init();
    
    OLED_Init();
    Dri_74HC4066D653_Init();
    Dri_HEF4052B_Init();

    // SGM58301_Init();

    debug_Println( "init done" );



    while (1) {


        
    }
}

