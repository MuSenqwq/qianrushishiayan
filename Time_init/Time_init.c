//初始化定时器TIM3
#include "Time_init.h"

void TIM3_Configuration( ) //TIME3定时器初始化配置
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;  //定义定时器配置结构体
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);//挂接时钟
	
	TIM_ClearITPendingBit(TIM3,TIM_IT_Update);//清除 TIMx 的中断待处理位 

	TIM_TimeBaseStruct.TIM_Period=5999;//初值 3秒
	TIM_TimeBaseStruct.TIM_Prescaler=35999;//预分频    72000000/36000=2000  1/2000*x=3
	TIM_TimeBaseStruct.TIM_ClockDivision=0;
	TIM_TimeBaseStruct.TIM_CounterMode=TIM_CounterMode_Up;//向上计数

	/*根据 TIM_TimeBaseInitStruct 中指定的参数初始化 TIMx 的时间基数单位 */
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseStruct);

	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);//使能指定的 TIM 中断 
	TIM_Cmd(TIM3,ENABLE);	 //使能TIMx 外设 
}

void TIM3_NVIC_Configuration( )  //中断优先级初始化
{
  NVIC_InitTypeDef NVIC_InitStructure; //含义见外部中断优先级配置
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1); 
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn; 
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1; 
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
	NVIC_Init(&NVIC_InitStructure);
}

void Time_init() //TIME3初始化
{
TIM3_Configuration( );
TIM3_NVIC_Configuration( );
}	 
