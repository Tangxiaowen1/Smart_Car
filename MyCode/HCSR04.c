#include "main.h"
#include "HCSR04.h"
#include "Delay.h"
#include "tim.h"
#include "my_servo.h"
#include "pwm.h"

uint32_t time;
uint32_t HCSR04_M=0;  //转到中间 超声波测到的距离
uint32_t HCSR04_L=0;  //转到左边 超声波测到的距离
uint32_t HCSR04_R=0;  //转到右边 超声波测到的距离


//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//	if(htim->Instance == TIM4)
//	{
//		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5) == 1)
//		{
//			time++;//1等于0.0001s = 100us
//		}
//	}
//}

void HCSR04_Start(void)
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);//发出一个高电平信号
	Delay_us(45);//大于10us就可以了
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
	
	time = 0;
	HAL_TIM_Base_Start_IT(&htim4);  //开中断＋计时器
}


uint32_t HCSR04_GetValue(void)
{
	HCSR04_Start();
	Delay_ms(100);
	HAL_TIM_Base_Stop_IT(&htim4);  //关中断＋计时器
	
	
	if(time >235) time = 0;  //测4米约需 23.5ms，要是大于4米就返回0米
	
    // 计算距离：
    // Time * 0.0001s 为 Echo 高电平总时间（单位：秒）
    // 声速约 340m/s → 34000cm/s
    // 往返时间，实际距离 = (time_sec * 34000) / 2
    return ((time * 0.0001f) * 34000) / 2;
}

void HCSR04_GetData(void)
{
	//中间
	Servo_SetAngle(90);
	HCSR04_M = HCSR04_GetValue();
	
	//左边
	Servo_SetAngle(150);
	HCSR04_L = HCSR04_GetValue();
	
	//右边
	Servo_SetAngle(30);
	HCSR04_R = HCSR04_GetValue();
	
	//回正
	Servo_SetAngle(90);
}


//避障任务
void Avoidance(void)
{
	HCSR04_M = HCSR04_GetValue();
	
	if(HCSR04_M>0 && HCSR04_M <=20)
	{
		Set_Speed(0,0);
		HCSR04_GetData();
		if(HCSR04_L >=HCSR04_R)
		{
			Set_Speed(-2600,-2600);
			Delay_ms(500);
			Set_Speed(0,0);
			Delay_ms(200);
			Set_Speed(-2600,2600);  //左转
			Delay_ms(600);
		}
		
		else
		{
			Set_Speed(-2600,-2600);
			Delay_ms(500);
			Set_Speed(0,0);
			Delay_ms(200);
			Set_Speed(2600,-2600);  //右转
			Delay_ms(600);
		}
	}
	
	else
	{
		Set_Speed(2800,2800);
	}
}


