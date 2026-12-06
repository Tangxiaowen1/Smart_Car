#include "main.h"
#include "tim.h"
#include "HCSR04.h"
#include "trace.h"
#include "FreeRTOS.h"
#include "task.h"

extern uint8_t rx_Byte;
extern uint16_t HCSR04_Distance;

void Set_Speed(int Left_Speed,int Right_Speed)
{
	if(Left_Speed > 0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,0);  //AIN2低
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_6,1);  //AIN1高
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,Left_Speed);
	}
	else if(Left_Speed < 0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,1);  //AIN2高
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_6,0);  //AIN1低
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,-Left_Speed);
	}
	else
	{
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,0);
	}
	
	
	
	if(Right_Speed > 0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_7,1);  //BIN1高
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,0);  //BIN2低
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,Right_Speed);
	}
	else if(Right_Speed < 0)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_7,0);  //BIN1低
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,1);  //BIN2高
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,-Right_Speed);
	}
	else
	{
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,0);
	}
}

void Motor_Task(uint8_t BuleTeeth_Data)
{
	while(1)
	{
		switch(rx_Byte)
	  {
		  	case 0x00:
				Set_Speed(0,0); //停车
				HCSR04_Distance = HCSR04_GetValue();    //单位厘米
				break;
			case 0x01:
				Set_Speed(6500,6500); //直行
				break;
			case 0x02:
				Set_Speed(-6500,-6500); //后退
				break;
			case 0x03:
				Set_Speed(-6500,6500); //左转
				break;
			case 0x04:
				Set_Speed(6500,-6500); //右转
				break;
			case 0x05:
				Avoidance();              //避障
				break;
			case 0x06:
				Trace_mode();            //循迹
				break;
	  }

	  vTaskDelay(50);
	}  
}
