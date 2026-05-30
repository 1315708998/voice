#ifndef __SERVO_CONTROL_H
#define __SERVO_CONTROL_H

#include "stm32f10x.h"

// 舵机控制模块初始化
void Servo_Control_Init(void);

// 舵机控制主任务（主循环调用）
void Servo_Control_Task(void);

#endif
