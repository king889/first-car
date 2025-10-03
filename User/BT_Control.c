#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "Serial.h"
#include "Menu.h"
#define ADD 1 
#define REDUCE 2 
#define FORWARD 3
#define BACKWARD 4
#define LEFT 5
#define RIGHT 6
#define exit 68

uint8_t direction;
uint16_t Speed=50;

int BT_Control(){
	while(1){
	if (Serial_GetRxFlag() == 1){
		direction=Serial_GetRxData();
		if(direction==FORWARD){
			Motor1_SetSpeed(Speed);
			Motor2_SetSpeed(Speed);
		}
		else if (direction==BACKWARD){
			Motor1_SetSpeed(-Speed);
			Motor2_SetSpeed(-Speed);
		}
		else if(direction == LEFT){
			Motor1_SetSpeed(-Speed);  // 反转
			Motor2_SetSpeed(0);    // 完全停止（制动效果）
		}
		else if(direction == RIGHT){
			Motor1_SetSpeed(0);    // 完全停止
			Motor2_SetSpeed(Speed);   // 正转
		}

		else if(direction==exit){
			Motor1_SetSpeed(0);
			Motor2_SetSpeed(0);
			menu_control(68);
			break;

		}
		else if(direction==ADD){
			Speed+=10;
			menu_control(7);
			}
		else if(direction==REDUCE){
			Speed-=10;
			menu_control(7);
		}

		
		}
		
		}
}
	




