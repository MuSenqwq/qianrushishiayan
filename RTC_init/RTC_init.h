#ifndef _RTC_init_H
#define _RTC_init_H

#include "stm32f10x_rtc.h"//RTC操作头文件
#include "stm32f10x_bkp.h"//备份寄存器操作头文件
#include "stm32f10x_pwr.h"//功耗控制操作头文件
#include "misc.h"//中断优先级配置头文件

extern u8 time_flag;
extern u8 time_flag3s;

void RTC_Configuration(void); //RTC配置
void RTC_init(void); //启动RTC选择配置
#endif
/*
//获取RTC时间函数
RTC_GetCounter();

//秒中断函数
void RTC_IRQHandler(void)
{
   if(RTC_GetITStatus(RTC_IT_SEC)!=RESET)//读取中断标志进行判断
   {
   	RTC_ClearITPendingBit(RTC_IT_SEC);//清楚中断标志
		time_flags=1;//秒中断标志
   }
}

*/


