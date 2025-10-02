#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Menu.h"
#include "Motor.h"

uint8_t RxData;

int main(void)
{
	
	Motor_Init();
	Motor1_SetSpeed(50);
	Motor2_SetSpeed(50);
	
	Serial_Init();
	menu_control(5);
	
	menu_control(17);
	
	while (1)
	{
		
		
		
		if (Serial_GetRxFlag() == 1)
		{
			RxData = Serial_GetRxData();
			//OLED_ShowNum(1,1,RxData,1);
			menu_control(RxData);
			
		}

	}
}
