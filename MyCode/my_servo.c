#include "main.h"
#include "my_servo.h"
#include "tim.h"

void Servo_SetAngle(uint8_t Angle)
{
	//最大只有180°
	if(Angle > 180)
	{
		Angle = 180;
	}
	//50,0.5ms对应0°,250，2.5ms对应180
	uint32_t my_pulse = (Angle * 200 / 180) + 50;
	
	__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,my_pulse);
	HAL_Delay(500);
}
