#include "stm32f10x_it.h"
#include "stm32f10x_usart.h"
#include <string.h>
#include "servo.h" 

// 4个标志位（0=无动作，1=执行）
uint8_t light_on_flag  = 0;
uint8_t light_off_flag = 0;
uint8_t fan_on_flag    = 0;
uint8_t fan_off_flag   = 0;

char rx_buf[64];
uint8_t rx_cnt = 0;

void USART1_IRQHandler(void)
{
    uint8_t dat;
    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        dat = USART_ReceiveData(USART1);

        if(dat != '\r' && dat != '\n')
        {
            if(rx_cnt < 62) rx_buf[rx_cnt++] = dat;
        }
        else
        {
            rx_buf[rx_cnt] = '\0';

            // 设置标志位
            if( strcmp(rx_buf, "CMD_LIGHT_ON") == 0   				|| strstr(rx_buf, "btn-oms") != NULL )      light_on_flag = 1;
            else if( strcmp(rx_buf, "CMD_LIGHT_OFF") == 0 		|| strstr(rx_buf, "btn-33x") != NULL ) 			light_off_flag = 1;
            else if( strcmp(rx_buf, "CMD_FAN_ON") == 0 				|| strstr(rx_buf, "btn-n5g") != NULL )  	  fan_on_flag = 1;
            else if( strcmp(rx_buf, "CMD_FAN_OFF") == 0 			|| strstr(rx_buf, "btn-jq1") != NULL )  	  fan_off_flag = 1;
            else if( strcmp(rx_buf, "CMD_AC_ON") == 0 				|| strstr(rx_buf, "btn-hb4") != NULL ) ;
            else if( strcmp(rx_buf, "CMD_AC_OFF") == 0 				|| strstr(rx_buf, "btn-s1n") != NULL ) ;
            else if( strcmp(rx_buf, "CMD_AC_TEMP_UP") == 0 		|| strstr(rx_buf, "btn-zn7") != NULL ) ; 
            else if( strcmp(rx_buf, "CMD_AC_TEMP_DOWN") == 0 	|| strstr(rx_buf, "btn-zpf") != NULL ) ;

            rx_cnt = 0;
            memset(rx_buf, 0, 64);
        }
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}


// 天问语音串口中断：收到A/B/C/D，赋值标志位
void USART2_IRQHandler(void)
{
    uint8_t cmd;
    if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
        cmd = USART_ReceiveData(USART2);
        switch(cmd)
        {
            case 'A': light_on_flag  = 1; break;  // 语音开灯 = WiFi开灯
            case 'B': light_off_flag = 1; break;  // 语音关灯 = WiFi关灯
            case 'C': fan_on_flag    = 1; break;  // 语音开风机 = WiFi开风机
            case 'D': fan_off_flag   = 1; break;  // 语音关风机 = WiFi关风机
            default: break;
        }
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}



void HardFault_Handler(void)
{
	while(1);
}


