#include "DHT11.h"

#include "stdio.h"

void DHT11_clock(void)
{
RCC_APB2PeriphClockCmd(DHT11_RCCC_APB2Periph,ENABLE);	//使能AHB2外设时钟,GPIOA口

}	
		 
void DHT11_I(void) //设置DHT11引脚浮空输入模式
{
	GPIO_InitTypeDef GPIO_InitStructure;
  
	GPIO_InitStructure.GPIO_Pin=DHT11_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_Init(DHT11_PORT,&GPIO_InitStructure);
}

void DHT11_O(void) //设置DHT11引脚推挽输出模式
{
	GPIO_InitTypeDef GPIO_InitStructure;

	GPIO_InitStructure.GPIO_Pin=DHT11_PIN;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_Init(DHT11_PORT,&GPIO_InitStructure);
}

void DHT11_RST(void) //复位DHT11
{
    DHT11_O();
    DHT11_L;
    delay_ms(20);
    DHT11_H;
    delay_us(30);
}

u8 DHT11_Check(void) //检测DHT11是否连接
{
   u8 retry=0;
   
    DHT11_I();
    
    while(DHT11_Data==1 && retry<100)//等待低电平到来
    {
        retry++;
        delay_us(1);    
    }
    
    if(retry>=100) return 1;//DHT11 不存在
    retry=0;
    
    while(DHT11_Data==0 && retry<100)//等待高电平到来
    {
        retry++;
        delay_us(1);    
    }
    
    if(retry>=100) return 1;//DHT11 不存在
    //else retry=0;
    
    return 0; //检测到DHT11   
}

u8 DHT11_Read_Bit(void) //读一位数据
{
    while(DHT11_Data==1);//等待 高到低
    while(DHT11_Data==0);//等待 低到高
    
    delay_us(45);
    
    if(DHT11_Data==1)  return 1;//读到1的时序
    else return 0;//读到0的时序
}

u8 DHT11_Read_Byte(void) //读字节数据
{
    u8 i=0;
    u8 dat=0;
    
    for(i=0;i<8;i++)
    {
        dat<<=1;
        dat|=DHT11_Read_Bit();
    }
    
    return dat;
}

u8 DHT11_Read_Data(u8 *sd,u8 *wd) //读取、温湿度函数
{
    u8 buf[5];
    
    u8 i=0;
    
    DHT11_RST();
    
    if(DHT11_Check()==0)
    {
        for(i=0;i<5;i++)
        {
            buf[i]=DHT11_Read_Byte();
        }
        
        if(buf[0]+buf[1]+buf[2]+buf[3]==buf[4])
        {
            *sd=buf[0];
            *wd=buf[2];
            
            return 0;
        }
        else
        {
            return 1; //通讯错误
        }
    }
    else
    {
        return 1; //DHT11 不存在
    }
}

void DHT11_Test(void) //读取、显示温湿度函数
{
    u8 sd;
    u8 wd;
  
    if(DHT11_Read_Data(&sd,&wd)==0)
    {
        printf("当前环境相对湿度： %d%%\r\n",sd);
        printf("当前环境温度：     %d ℃\r\n",wd);
        printf("\r\n");
    }
    else
    {
        printf("DHT11温湿度传感器检测失败！\r\n");
    }
    
    delay_ms(1000);
}
/************************ 论坛地址 www.zxkjmcu.com ******************************/
