#include "stm32f10x.h"
#include "usart.h"
#include "servo.h"
#include "servo_control.h" 
#include "sys.h"

// 1秒延时
void delay_ms(uint32_t ms)  
{
    uint32_t i, j;
       for(i=0; i<ms; i++)    
            for(j=0; j<1100; j++);  
}

int main(void)
{
    // 初始化
    USART1_Init();
		USART2_Init();
    Servo_Init();
	  Servo_Control_Init(); 
    // 上电回90°
    Servo_SetAngle(1, 90);
    Servo_SetAngle(2, 90);

    while(1)
    {
        Servo_Control_Task();
    }
}
