#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Menu.h"
#include "Motor.h"
#include "String.h"
#include "BT_Control.h"
#include "servo.h"
#include "Radrr.h"
#include "Line.h"

uint8_t RxData;
char* current_path;

int main(void)
{
	
	Motor_Init();
	OLED_Init();
	
	Serial_Init();
	Servo_Init();
	Avoidance_Init();
	LineTracker_Init();
	menu_control(17);

	while (1)
	{
		//Line_Following();
		//Auto_Avoidance();
		char* current_path = get_current_menu_path();
		//Radar_Scan();
		
		//OLED_ShowString(1,1,current_path);
		
		if (Serial_GetRxFlag() == 1)
		{
			
			RxData = Serial_GetRxData();
			//OLED_ShowNum(1,1,RxData,1);
			menu_control(RxData);
			char* current_path = get_current_menu_path();
			if(strcmp(current_path, "5") == 0){
				BT_Control();
				}
			else if(strcmp(current_path, "6") == 0){
				Auto_Avoidance();
			}
			else if(strcmp(current_path, "7")==0){
				Line_Following();

			}

			
			
		//}

	//}
}
}
}		
//int main(void)
//{
    // 初始化
    //OLED_Init();
    //Motor_Init();       // 初始化电机驱动
	//LineTracker_Init(); // 初始化循迹传感器

    //OLED_ShowString(1, 1, "Starting...");
    //Delay_ms(1000);
    //OLED_Clear();

    // 开始循迹
    
    
    // 如果Line_Following退出，程序会停在这里
    //while(1)
    //{
	//	Line_Following();
    //}
//}