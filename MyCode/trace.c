#include "main.h"
#include "trace.h"
#include "pwm.h"


void Trace_mode(void)
{
	if(X1 == 0 && X3 == 0)Set_Speed (3000,3000);  //直行
	if(X1 == 1 && X3 == 0)Set_Speed (2800,0);  //右微调
	if(X1 == 0 && X3 == 1)Set_Speed (0,2800);  //左微调
	
	if(X2==1&&X1==1&&X3==1&&X4==0) Set_Speed(3000,0);
	if(X2==0&&X1==1&&X3==1&&X4==1) Set_Speed(0,3000);
	//左直角
	if(X1 == 0 && X2 == 0)
	{
		HAL_Delay(200);
		Set_Speed(0,0);
		HAL_Delay(500);
		do
		{
			Set_Speed (-3000,3000);
		}while(X3 == 0);
	}
	
	//右直角
	if(X3 == 0 && X4 == 0)
	{
		HAL_Delay(200);
		Set_Speed(0,0);
		HAL_Delay(500);
		do
		{
			Set_Speed (3000,-3000); 
		}while(X1==0);
	}
}
