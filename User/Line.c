#include "stm32f10x.h"
#include "OLED.h"
#include "Delay.h"
#include <stdio.h>
#include "serial.h"
#include "menu.h"

// 函数声明
void LineTracker_Init(void);
void Line_Following(void);
void Motor1_SetSpeed(int8_t Speed);
void Motor2_SetSpeed(int8_t Speed);

// 巡线传感器引脚定义
#define SENSOR_OUT1     GPIO_Pin_14  // 最左侧 (OUT1 - PB14) X1
#define SENSOR_OUT2     GPIO_Pin_15  // 左侧 (OUT2 - PB15)   X2
#define SENSOR_OUT3     GPIO_Pin_12  // 右侧 (OUT3 - PB12)   X3
#define SENSOR_OUT4     GPIO_Pin_13  // 最右侧 (OUT4 - PB13) X4

// 传感器状态变量
uint8_t X1, X2, X3, X4;

/**
 * @brief 巡线传感器初始化
 */
void LineTracker_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  // 上拉输入
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/**
 * @brief 读取传感器状态
 */
void Read_Sensors(void) {
    // 读取传感器状态 (高电平表示检测到黑线，低电平表示白线)
    X1 = GPIO_ReadInputDataBit(GPIOB, SENSOR_OUT1);
    X2 = GPIO_ReadInputDataBit(GPIOB, SENSOR_OUT2);
    X3 = GPIO_ReadInputDataBit(GPIOB, SENSOR_OUT3);
    X4 = GPIO_ReadInputDataBit(GPIOB, SENSOR_OUT4);
}

/**
 * @brief 设置小车速度 (修正版本)
 */
void Set_Car_Speed(int16_t left_speed, int16_t right_speed) {
    // 直接使用速度值，不需要转换
    int8_t left = (int8_t)(left_speed / 40);   // 4000/40 = 100
    int8_t right = (int8_t)(right_speed / 40);
    
    Motor1_SetSpeed(left);
    Motor2_SetSpeed(right);
}

/**
 * @brief 巡线任务
 */
void Trace_task(void) {
    Read_Sensors();
    
    if(X1==0 && X3==0) {
        Set_Car_Speed(4000, 4000);    // 直行
    }
    else if(X1==1 && X3==0) {
        Set_Car_Speed(0, 4000);       // 左转 (左轮停，右轮转)
    }
    else if(X1==0 && X3==1) {
        Set_Car_Speed(4000, 0);       // 右转 (左轮转，右轮停)
    }
    else if(X2==0 && X1==1 && X3==1 && X4==1) {
        Set_Car_Speed(0, 4800);       // 急左转
    }
    else if(X2==1 && X1==1 && X3==1 && X4==0) {
        Set_Car_Speed(4800, 0);       // 急右转
    }
    else {
        Set_Car_Speed(4000, 4000);    // 默认直行
    }
}

/**
 * @brief 主巡线函数
 */
void Line_Following(void) {
    char buffer1[32];
	char buffer2[32];
    uint8_t direction;
	//Serial_Init();
    while(1) {
        Trace_task();
        
        // 显示传感器状态
        Read_Sensors();
        sprintf(buffer1,"X1:%d X2:%d",X1,X2);
        sprintf(buffer2,"X3:%d X4:%d",X3,X4);
		OLED_ShowString(1, 1, buffer1);
		OLED_ShowString(2,1,buffer2);
        if (Serial_GetRxFlag() == 1){
			direction=Serial_GetRxData();
			if(direction==68){
				Motor1_SetSpeed(0);
				Motor2_SetSpeed(0);
				menu_control(68);
				break;
					
			}
		}
        Delay_ms(10);
    }
}
