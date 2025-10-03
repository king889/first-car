#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Menu.h"
#include "Motor.h"
#include "String.h"
#include "BT_Control.h"
#include "servo.h"

uint8_t RxData;
char* current_path;

int main(void)
{
	
	Motor_Init();
//	Motor1_SetSpeed(50);
//	Motor2_SetSpeed(50);
	
	Serial_Init();
	Servo_Init();
	Servo_SetAngle(15);
	menu_control(5);
	
	menu_control(17);
	
	while (1)
	{
		char* current_path = get_current_menu_path();
		
		
		//OLED_ShowString(1,1,current_path);
		
		if (Serial_GetRxFlag() == 1)
		{
			RxData = Serial_GetRxData();
			//OLED_ShowNum(1,1,RxData,1);
			menu_control(RxData);
			if(strcmp(current_path, "5") == 0){
				
				BT_Control();
				
			
			}

			
			
		}

	}
}
