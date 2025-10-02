#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Menu.h"

uint8_t RxData;

int main(void)
{
	
	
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
