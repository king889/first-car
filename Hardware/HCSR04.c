#include "HCSR04.h"
#include "delay.h"

static uint32_t Echo_Time = 0;  // 用于存储Echo高电平持续时间

/**
 * @brief  初始化HC-SR04超声波模块
 */
void HCSR04_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 使能GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    // 配置Trig引脚
    GPIO_InitStructure.GPIO_Pin = HCSR04_TRIG_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(HCSR04_TRIG_PORT, &GPIO_InitStructure);
    
    // 配置Echo引脚
    GPIO_InitStructure.GPIO_Pin = HCSR04_ECHO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(HCSR04_ECHO_PORT, &GPIO_InitStructure);
    
    // 初始化Trig为低电平
    GPIO_ResetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);
}

/**
 * @brief  获取距离值(毫米)
 * @return 距离值(mm)，错误时返回-1
 */
int HCSR04_GetDistance(void)
{
    uint32_t timeout = 0;
    uint32_t time_count = 0;
    
    // 发送触发信号(至少10us的高电平脉冲)
    GPIO_SetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);
    Delay_us(20);  // 20us触发脉冲
    GPIO_ResetBits(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN);
    
    // 等待Echo变高电平(超时保护)
    timeout = 0;
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 0)
    {
        Delay_us(1);
        timeout++;
        if(timeout > 1000) return -1; // 超时返回错误值
    }
    
    // 测量Echo高电平持续时间
    time_count = 0;
    while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == 1)
    {
        Delay_us(1);
        time_count++;
        if(time_count > 60000) return -1; // 超时返回错误值
    }
    
    Echo_Time = time_count;
    
    // 距离计算: 声速340m/s = 340000mm/s
    // 距离(mm) = (time_count * 1us * 340000) / 2 = time_count * 340 / 2000
    int distance_mm = (Echo_Time * 340) / 2000;
    
    // 限制有效范围(20mm-4000mm)
    if(distance_mm < 20 || distance_mm > 4000)
        return -1;
    
    return distance_mm;
}
