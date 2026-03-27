#include "stm32f10x.h"

void PWM_Init(void)
{
    // 1. 开启时钟 (TIM2, TIM3, GPIO)
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);
    
    // 2. GPIO配置 (复用推挽)
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    
    // TIM2_CH2 -> PA1 (右电机PWM)
    // TIM2_CH3 -> PA2 (左电机PWM) - 注意: 原代码中TIM2配置了CH2和CH3，但PWM_SetCompare只写了CH2/CH3，这里修正为常用引脚
    // 根据你的Motor.c，似乎使用了PA1, PA2, PB1
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2; 
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // TIM3_CH4 -> PB1 (舵机或其它)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 3. 时基单元配置
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    // 电机PWM频率: 72M / 36 / 100 = 20kHz (消噪)
    TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1; 
    TIM_TimeBaseInitStructure.TIM_Period = 100 - 1; // ARR
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    // 舵机PWM频率: 72M / 72 / 20000 = 50Hz (20ms周期)
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1; 
    TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1; // 20ms
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    // 4. 输出比较 (PWM模式)
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;

    // 配置 TIM2_CH2 (PA1), TIM2_CH3 (PA2)
    TIM_OC2Init(TIM2, &TIM_OCInitStructure);
    TIM_OC3Init(TIM2, &TIM_OCInitStructure);

    // 配置 TIM3_CH4 (PB1) - 舵机
    TIM_OC4Init(TIM3, &TIM_OCInitStructure);

    // 5. 启动定时器
    TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
}

// 设置比较值 (控制占空比/速度)
void PWM_SetCompare2(uint16_t Compare)
{
    TIM_SetCompare2(TIM2, Compare);
}

void PWM_SetCompare3(uint16_t Compare) 
{
    TIM_SetCompare3(TIM2, Compare);
}

void PWM_SetCompare4(uint16_t Compare) 
{
    TIM_SetCompare4(TIM3, Compare);
}
