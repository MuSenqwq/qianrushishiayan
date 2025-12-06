#include "USART_init.h"


void USART_gpio_init(void)	//USART1时钟、引脚初始化
{
  GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);	//使能AHB2外设时钟,GPIOA口
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);	//使能AHB2外设时钟,USART1
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);		//使能AHB2外设时钟，功能复用IO时钟 
	
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_9;//TX
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;					//推挽输出 
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10;//RX
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;		//浮空输入 
	GPIO_Init(GPIOA,&GPIO_InitStructure);		
}

void USART_Configuration(void)	//配置USART1
{
  USART_InitTypeDef  USART_InitStructure;

	USART_InitStructure.USART_BaudRate=115200;								//波特率115200bps
	USART_InitStructure.USART_WordLength=USART_WordLength_8b;	//8位数据
	USART_InitStructure.USART_StopBits=USART_StopBits_1;			//1位停止位
	USART_InitStructure.USART_Parity=USART_Parity_No;					//无奇偶校验
	USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;	//无硬件流控制
	USART_InitStructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;	//使能接收、发送

	USART_Init(USART1,&USART_InitStructure);      //初始化外设USART1寄存器
	//USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);	//使能USART1中断
	USART_Cmd(USART1,ENABLE);											//使能 USART1外设
	//USART_ClearFlag(USART1,USART_FLAG_TC);				//清除USART1的待处理（中断）标志位 
}

void NVIC_Configuration( )  //中断优先级初始化
{
  NVIC_InitTypeDef NVIC_InitStructure; //含义见外部中断优先级配置
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1); 
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn; 
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2; 
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
	NVIC_Init(&NVIC_InitStructure);
}

void USART_init() //USART1初始化
{
USART_gpio_init();			//USART1时钟、引脚初始化
USART_Configuration( );	//配置USART1
//NVIC_Configuration( );	//中断优先级初始化
}


