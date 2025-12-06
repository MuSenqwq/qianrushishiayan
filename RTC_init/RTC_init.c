
#include "RTC_init.h"
void RTC_Configuration(void) //RTC配置
{
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR,ENABLE); //使能功耗控制时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP,ENABLE); //使能BKP时钟	
	PWR_BackupAccessCmd(ENABLE);//允许访问BKP区域	
	BKP_DeInit();//复位BKP	
	RCC_LSEConfig(RCC_LSE_ON);//使能外部低速晶振 32.768K	
	while(RCC_GetFlagStatus(RCC_FLAG_LSERDY)==RESET);	//等待外部低速晶振就绪
	RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);//选择RTC外部时钟为低速晶振 32.768K	
	RCC_RTCCLKCmd(ENABLE);//使能RTC时钟	
	RTC_WaitForSynchro();//等待RTC寄存器同步	
	RTC_WaitForLastTask();//等待写RTC寄存器完成	
	RTC_ITConfig(RTC_IT_SEC,ENABLE);//使能RTC秒中断	
	RTC_WaitForLastTask();//等待写RTC寄存器完成	
	RTC_SetPrescaler(32767);//设置预分频	
	RTC_WaitForLastTask();//等待写RTC寄存器完成
}	
void RTC_init(void) //启动RTC选择配置
{
  /*配置RTC中断优先级*/
	NVIC_InitTypeDef NVIC_InitStructure; 
	NVIC_InitStructure.NVIC_IRQChannel = RTC_IRQn; 
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2; 
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
	NVIC_Init(&NVIC_InitStructure);
	
	/* 0xA5A5为首次运行设置的数据标志（数据可自定义），若与首次设置不同，
则说明是第一次运行，需要进行运行RTC配置函数；若与首次设置相同，则执行else部分设置	*/
	if(BKP_ReadBackupRegister(BKP_DR1)!=0xA5A5)
	{
	 	RTC_Configuration();//运行RTC配置函数		
	  RTC_WaitForLastTask();//等待写RTC寄存器完成		
		RTC_SetCounter(0x0);//设置时间初值		
	  RTC_WaitForLastTask();//等待写RTC寄存器完成		
		BKP_WriteBackupRegister(BKP_DR1,0xA5A5);//写配置标志
	}
	else
	{	
		RTC_WaitForSynchro();//等待RTC寄存器同步		
		RTC_WaitForLastTask();//等待写RTC寄存器完成		
	  RTC_ITConfig(RTC_IT_SEC,ENABLE);//使能RTC秒中断       
		RTC_WaitForLastTask(); //等待写RTC寄存器完成
	}
	RCC_ClearFlag();//清除RTC的待处理标志位
}
