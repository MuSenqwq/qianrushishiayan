#ifndef _Time_init_H
#define _Time_init_H


#include "stm32f10x.h"
#include "stm32f10x_tim.h"
#include "misc.h"

extern u8 count; //中断次数计数器
extern u8 time_flag;//定时3秒到的标志位

void TIM3_Configuration(void); //TIME3定时器初始化配置 
void TIM3_NVIC_Configuration(void); //中断优先级初始化
void  Time_init(void);         //TIME3初始化
#endif 
/*

void TIM3_IRQHandler(void)  //定时器中断服务程序
{

TIM_ClearITPendingBit(TIM3,TIM_IT_Update);//清除 TIMx 的中断待处理位  

	{
  			
	}

}


*/
