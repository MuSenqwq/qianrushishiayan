#ifndef _DHT11_H  //宏定义，定义文件名称
#define _DHT11_H
#include "stm32f10x.h"
#define DHT11_PIN GPIO_Pin_1  //宏定义，定义文件名称
#define DHT11_PORT GPIOA
#define DHT11_RCCC_APB2Periph   RCC_APB2Periph_GPIOA

#define DHT11_L   GPIO_ResetBits(DHT11_PORT,DHT11_PIN)
#define DHT11_H   GPIO_SetBits(DHT11_PORT,DHT11_PIN)
#define DHT11_Data   GPIO_ReadInputDataBit(DHT11_PORT,DHT11_PIN)  //读引脚数据

void DHT11_Test(void);
u8 DHT11_Read_Data(u8 *sd,u8 *wd); //读取、温湿度函数
//RCC_APB2PeriphClockCmd(DHT11_RCCC_APB2Periph,ENABLE);
#endif

/*
主程序初始化时添加
RCC_APB2PeriphClockCmd(DHT11_RCCC_APB2Periph,ENABLE); //挂接DHT11引脚时钟

*/
