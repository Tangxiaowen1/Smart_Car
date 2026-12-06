#ifndef __TRACE_H
#define __TRACE_H

#define X1 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)
#define X2 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)
#define X3 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_10)
#define X4 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_11)

void Trace_mode(void);

#endif
