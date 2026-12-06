#ifndef __MY_USART1_H
#define __MY_USART1_H



void My_USART1_Init(void);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void BuleTeeth_Task(void);


#endif
