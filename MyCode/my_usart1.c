#include "main.h"
#include "usart.h"
#include "my_usart1.h"
#include "FreeRTOS.h"
#include "queue.h"

uint8_t RX_Data;
uint8_t rx_Byte;

QueueHandle_t BuleTeeth;

void BuleTeeth_Task(void)
{
	//创建蓝牙队列
	BuleTeeth = xQueueCreate(8,1); 
	
	while(1)
	{
		xQueueReceive(BuleTeeth,&rx_Byte,portMAX_DELAY);
		
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		//写队列
		xQueueSendFromISR(BuleTeeth,&RX_Data,NULL);
		
		//重新开启中断接收
		HAL_UART_Receive_IT(&huart1,&RX_Data,1);
	}
}

void My_USART1_Init(void)
{
	//开启中断接收
	HAL_UART_Receive_IT(&huart1,&RX_Data,1);
}
