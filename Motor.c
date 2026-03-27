#include "stm32f10x.h"
#include "PWM.h"

void Motor_Init(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    PWM_Init(); // 初始化PWM
}

// 左电机控制
void LeftMotor_Speed(int8_t Speed) {
    if(Speed > 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_4);    // IN1 = 1
        GPIO_ResetBits(GPIOA, GPIO_Pin_5);   // IN2 = 0
        PWM_SetCompare3(Speed);              // PWMA (假设接PA2对应TIM2_CH3)
    } else if(Speed == 0) {
        // 刹车或悬空 (这里设置为刹车: IN1=1, IN2=1)
        GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5);
        PWM_SetCompare3(0);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_4);   // IN1 = 0
        GPIO_SetBits(GPIOA, GPIO_Pin_5);     // IN2 = 1
        PWM_SetCompare3(-Speed);             // 负数取反
    }
}

// 右电机控制
void RightMotor_Speed(int8_t Speed) {
    if(Speed > 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_6);     // IN3 = 1
        GPIO_ResetBits(GPIOA, GPIO_Pin_7);   // IN4 = 0
        PWM_SetCompare2(Speed);              // PWMB (假设接PA1对应TIM2_CH2)
    } else if(Speed == 0) {
        GPIO_ResetBits(GPIOA, GPIO_Pin_6 | GPIO_Pin_7);
        PWM_SetCompare2(0);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_6);   // IN3 = 0
        GPIO_SetBits(GPIOA, GPIO_Pin_7);     // IN4 = 1
        PWM_SetCompare2(-Speed);
    }
}