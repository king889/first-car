#include "stm32f10x.h"
#include "OLED.h"
#include "Delay.h"
#include <stdio.h>
#include "serial.h"
#include "menu.h"


void Servo_Init(void);
void Servo_SetAngle(float Angle);
void HCSR04_Init(void);
int HCSR04_GetDistance(void);
void Motor1_SetSpeed(int8_t Speed);
void Motor2_SetSpeed(int8_t Speed);
void Avoidance_Init(void);
void Auto_Avoidance(void);


#define SAFE_DISTANCE 100  // 安全距离1000mm
#define MOVE_SPEED 100      // 前进速度
#define TURN_SPEED 100      // 转向速度
#define CHECK_INTERVAL 500  // 检查间隔(ms)


uint16_t Distance;
/**
 * @brief 避障系统初始化
 */
void Avoidance_Init(void) {
    Servo_Init();
    HCSR04_Init();
    OLED_Init();
    Servo_SetAngle(90);  // 舵机初始化到前方
    Delay_ms(1000);
}

/**
 * @brief 测量指定角度的距离
 * @param angle 舵机角度(0-180)
 * @return 距离(mm)
 */
int Get_Distance_At_Angle(int angle) {
    int distance;
    Servo_SetAngle(angle);
    Delay_ms(300);  // 等待舵机稳定
    distance = HCSR04_GetDistance();  // 单位是mm
    return distance;
}

/**
 * @brief 前进
 */
void Move_Forward(void) {
    Motor1_SetSpeed(MOVE_SPEED);
    Motor2_SetSpeed(MOVE_SPEED);
}

/**
 * @brief 后退
 */
void Move_Backward(void) {
    Motor1_SetSpeed(-MOVE_SPEED);
    Motor2_SetSpeed(-MOVE_SPEED);
}

/**
 * @brief 左转 - 制动转弯（只有左轮转动）
 */
void Turn_Left(void) {
    Motor1_SetSpeed(0);           // 左轮制动
    Motor2_SetSpeed(TURN_SPEED);  // 右轮前进
}

/**
 * @brief 右转 - 制动转弯（只有右轮转动）
 */
void Turn_Right(void) {
    Motor1_SetSpeed(TURN_SPEED);  // 左轮前进
    Motor2_SetSpeed(0);           // 右轮制动
}

/**
 * @brief 停止
 */
void Stop(void) {
    Motor1_SetSpeed(0);
    Motor2_SetSpeed(0);
}

/**
 * @brief 智能拐弯避障 - 先后退再处理，使用制动转弯
 */
void Smart_Avoidance(void) {
    int left_distance, right_distance;
    
    // 停止
    Stop();
    Delay_ms(200);
    
    // 先后退一点
    Move_Backward();
    Delay_ms(1000);
    Stop();
    Delay_ms(200);
    
    // 测量左侧距离
    left_distance = Get_Distance_At_Angle(180);
    Delay_ms(300);
    
    // 测量右侧距离
    right_distance = Get_Distance_At_Angle(0);
    Delay_ms(300);
    
    // 根据左右距离选择转弯方向
    if(left_distance > right_distance) {
        // 左转（制动转弯）
        Turn_Left();
        Delay_ms(2500);
    } else {
        // 右转（制动转弯）
        Turn_Right();
        Delay_ms(2500);
    }
    
    // 停止并重新指向正前方
    Stop();
    Delay_ms(200);
    Servo_SetAngle(90);
    Delay_ms(300);
}

/**
 * @brief 自动避障函数 - 持续前进模式
 */
void Auto_Avoidance(void) {
    static int front_distance;
    static int check_counter = 0;
    static int is_avoiding = 0;  // 避障状态标志
    char buffer[32];
    uint8_t direction;
	while(1){
    
    direction=Serial_GetRxData();
	check_counter++;
    
    if(check_counter >= (CHECK_INTERVAL/10)) {  // 每CHECK_INTERVAL毫秒检查一次
        check_counter = 0;
        
        // 快速检测前方距离
        front_distance = Get_Distance_At_Angle(90);
        
        // 显示距离信息
        sprintf(buffer, "Dist:%d mm", front_distance);
        OLED_Clear();
		OLED_ShowString(2, 1, buffer);
        
        // 如果前方有障碍且不在避障过程中
        if(front_distance <= SAFE_DISTANCE && front_distance > 0 && !is_avoiding) {
            is_avoiding = 1;  // 设置避障标志
            
            // 执行智能拐弯避障
            Smart_Avoidance();
        }
        // 如果前方安全且正在避障
        else if(front_distance > SAFE_DISTANCE && is_avoiding) {
            is_avoiding = 0;  // 清除避障标志
        }
    }
    

    if(!is_avoiding) {
        Move_Forward();
    }
	if (Serial_GetRxFlag() == 1){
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
