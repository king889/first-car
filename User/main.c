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

//int main(void)
//{
	
	//Motor_Init();
//	Motor1_SetSpeed(50);
//	Motor2_SetSpeed(50);
	
	//Serial_Init();
	//Servo_Init();
	//Servo_SetAngle(15);
	//menu_control(5);
	//Radar_Init();
	//menu_control(17);
	//Avoidance_Init();
	//LineTracker_Init();

	//while (1)
	//{
		//Line_Following();
		//Auto_Avoidance();
		//char* current_path = get_current_menu_path();
		//Radar_Scan();
		
		//OLED_ShowString(1,1,current_path);
		
		//if (Serial_GetRxFlag() == 1)
		//{
			//RxData = Serial_GetRxData();
			//OLED_ShowNum(1,1,RxData,1);
			//menu_control(RxData);
			//if(strcmp(current_path, "5") == 0){
				
				//BT_Control();
				
			
			//}

			
			
		//}

	//}
//}

		
int main(void)
{
    // 初始化
    OLED_Init();
    Motor_Init();       // 初始化电机驱动
	LineTracker_Init(); // 初始化循迹传感器

    OLED_ShowString(1, 1, "Starting...");
    Delay_ms(1000);
    OLED_Clear();

    // 开始循迹
    
    
    // 如果Line_Following退出，程序会停在这里
    while(1)
    {
		Line_Following();
    }
}