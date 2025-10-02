#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "Serial.h"
#define ADD 1 
#define REDUCE 2 
#define FORWARD 3
#define BACKWARD 4
#define LEFT 5
#define RIGHT 6
#define exit 68

uint8_t direction;
uint16_t Speed;

int BT_Control(){
	Serial_Init();
	while(1){
	if (Serial_GetRxFlag() == 1){
		direction=Serial_GetRxData();
		if(direction==FORWARD){
			Motor1_SetSpeed(50);
			Motor2_SetSpeed(50);
		if(direction==BACKWARD){
			Motor1_SetSpeed(-50);
			Motor2_SetSpeed(-50);
		
		}
		
		}
	}
	


}
}
