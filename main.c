#include "stm32f10x.h"
#include "OLED.h"
#include "SmartCar.h"
#include "LineWalking.h"
#include "Delay.h"
#include "Motor.h"

// 定义逻辑电平 (根据你的传感器实际情况调整)
#define ON  0  // 假设检测到黑线为高电平 (或低电平，请实测)
#define OFF 1

uint8_t L1, L2, R1, R2;

int main(void) {
    // 1. 硬件初始化
    OLED_Init();
    SmartCar_Init();
    LineWalking_Init();
    
    OLED_ShowString(1, 1, "SmartCar Running");
    OLED_ShowString(2, 1, "Status: ");
  
	RightMotor_Speed(-30);
	LeftMotor_Speed(1);
	Delay_s(10);    
	//Turn_Left(50);
	//Delay_ms(1000);    
	
	while (1) 
	{

		
        // 2. 读取传感器
        Get_LineWalking(&L1, &L2, &R1, &R2);
        
        // 显示传感器状态用于调试 (OLED第3行)
        OLED_ShowNum(3, 1, L2, 1); OLED_ShowNum(3, 2, L1, 1);
        OLED_ShowNum(3, 3, R1, 1); OLED_ShowNum(3, 4, R2, 1);
    
        // 3. 核心循迹逻辑 (状态机)
        // 优化：增加了对异常状态（如全0）的处理
        if (L2 == ON && L1 == OFF && R1 == OFF && R2 == ON) {
            OLED_ShowString(2, 10, "Forward");
            Move_Forward();
        }
        // 右侧偏离，右轮减速或左转
        else if (L2 == ON && L1 == ON && R1 == OFF && R2 == ON) {
            OLED_ShowString(2, 10, "Turn Right S");
            Turn_Right(20); // 小幅度修正
        }
        else if (L2 == ON && L1 == ON && R1 == ON && R2 == OFF) {
            OLED_ShowString(2, 10, "Turn Right M");
            Turn_Right(40); // 中幅度修正
        }        
	 	else if (L2 == ON && L1 == ON && R1 == ON && R2 == ON) {
            OLED_ShowString(2, 10, "Turn Right H");
            Turn_Right(50); // 大幅度修正 (可能已经严重偏离)
        }
        // 左侧偏离，左轮减速或右转
        else if (L2 == ON && L1 == OFF && R1 == ON && R2 == ON) {
            OLED_ShowString(2, 10, "Turn Left S ");
            Turn_Left(20);
        }
        else if (L2 == OFF && L1 == ON && R1 == ON && R2 == ON) {
            OLED_ShowString(2, 10, "Turn Left M ");
            Turn_Left(40);
        }
	 	else if (L2 == ON && L1 == ON && R1 == ON && R2 == ON) {
            OLED_ShowString(2, 10, "Turn Left H  ");
            Turn_Left(50);
        }
        // 极端情况：掉头或寻找线路
        else {
            OLED_ShowString(2, 10, "Searching...");
            // 原地旋转寻找黑线
	 		Turn_Right(50);
            //Clockwise_Rotation(); 
            // 注意：你需要在SmartCar.c中添加Clockwise_Rotation函数，或者调用Turn_Right(50)
            // 如果长时间找不到，可能需要后退
        }
        
        // 延时防抖 (如果是中断驱动则不需要)
        Delay_ms(10); 
    }
}