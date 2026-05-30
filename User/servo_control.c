#include "servo_control.h"
#include "servo.h"
#include "sys.h" 

extern void delay_ms(uint32_t ms);

// 舵机控制模块初始化
void Servo_Control_Init(void)
{
    // 需要添加舵机控制相关的初始化代码
}

// 舵机控制逻辑封装
void Servo_Control_Task(void)
{
    // ===================== 灯光开：45° → 1s → 90° =====================
    if(light_on_flag)
    {
        Servo_SetAngle(1, 45);
        delay_ms(1000);
        Servo_SetAngle(1, 90);
        light_on_flag = 0;
    }
    // ===================== 灯光关：135° → 1s → 90° =====================
    if(light_off_flag)
    {
        Servo_SetAngle(1, 135);
        delay_ms(1000);
        Servo_SetAngle(1, 90);
        light_off_flag = 0;
    }
    // ===================== 抽风机开：45° → 1s → 90° =====================
    if(fan_on_flag)
    {
        Servo_SetAngle(2, 45);
        delay_ms(1000);
        Servo_SetAngle(2, 90);
        fan_on_flag = 0;
    }
    // ===================== 抽风机关：135° → 1s → 90° =====================
    if(fan_off_flag)
    {
        Servo_SetAngle(2, 135);
        delay_ms(1000);
        Servo_SetAngle(2, 90);
        fan_off_flag = 0; 
    }
}
