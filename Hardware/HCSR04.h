#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"

// 引脚定义
#define HCSR04_TRIG_PIN     GPIO_Pin_4
#define HCSR04_ECHO_PIN     GPIO_Pin_5
#define HCSR04_TRIG_PORT    GPIOA
#define HCSR04_ECHO_PORT    GPIOA

// 函数声明
void HCSR04_Init(void);
int HCSR04_GetDistance(void);  // 返回毫米距离

#endif
