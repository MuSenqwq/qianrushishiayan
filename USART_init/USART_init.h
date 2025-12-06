#ifndef _USART_init_H
#define _USART_init_H

#include "stm32f10x.h"
#include "misc.h"
#include "stm32f10x_usart.h"

void USART_gpio_init(void); 		//USART1时钟、引脚初始化
void USART_init(void);					//USART1初始化
void USART_Configuration(void);	//配置USART1
void NVIC_Configuration( void);	//USART1优先级初始化

#endif

