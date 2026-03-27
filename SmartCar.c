#include "stm32f10x.h"
#include "Motor.h"

void SmartCar_Init(void) {
    Motor_Init();
}

void Move_Forward(void) {
    LeftMotor_Speed(30);  // 根据实际测试调整速度
    RightMotor_Speed(30);
}

void Move_Backward(void) {
    LeftMotor_Speed(-30);
    RightMotor_Speed(-30);
}

void Car_Stop(void) {
    LeftMotor_Speed(0);
    RightMotor_Speed(0);
}

void Turn_Left(int8_t Speed) {
    // 原地左转：右轮前进，左轮停止或后退
    // 这里采用右轮前进，左轮停止 (适合小弯)
    LeftMotor_Speed(0);
    RightMotor_Speed(Speed); 
}

void Turn_Right(int8_t Speed) {
    LeftMotor_Speed(Speed);
    RightMotor_Speed(0);
}

// 如果需要差速转弯（更平滑），可以使用以下函数替换上面两个：
/*
void Turn_Left(int8_t Speed) {
    LeftMotor_Speed(Speed/2);   // 左轮慢
    RightMotor_Speed(Speed);    // 右轮快
}
void Turn_Right(int8_t Speed) {
    LeftMotor_Speed(Speed);
    RightMotor_Speed(Speed/2);
}
*/