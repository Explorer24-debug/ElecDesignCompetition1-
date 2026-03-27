#include "stm32f10x.h"

void LineWalking_Init(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 上拉输入 (红外通常输出低电平有效)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

// 读取传感器状态
void Get_LineWalking(uint8_t *L1, uint8_t *L2, uint8_t *R1, uint8_t *R2) {
    *L1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_10);
    *L2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11);
    *R1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12);
    *R2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13);
}