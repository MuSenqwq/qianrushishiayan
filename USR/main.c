
#include "USART_init.h" 
#include "DHT11.h"
#include "delay.h" 
#include "stdio.h"
#include "RTC_init.h"
#include "oled.h"

//重定向函数（printf）
int fputc(int c, FILE *stream)
{
USART1->DR = c;//将c赋给串口1的DR寄存器，也可以是其他的串口
 while(!(USART1->SR & (1 << 7))){};//等待数据发送完成
 return c;
}

u8 sd;
u8 wd;

int main(void)
{
	 
	u32 TimeData=0;//存放读取RTC计数器值的变量
	  u32 hour=8*3600,minute=30*60,second=0;//存放时分秒的变量
	USART_init( );	//USART1初始化,详见例4-8
   RCC_APB2PeriphClockCmd(DHT11_RCCC_APB2Periph,ENABLE); //挂接DHT11引脚时钟
	RTC_init( ); //启动RTC选择配置
	 OLED_GPIO(); 	 	//初始化OLED所用引脚
	  OLED_Init();		//初始化OLED  
	  OLED_Clear();		//清屏

/*	显示图片
起始列坐标（0-127），起始行号（0-7），结束列坐标（0-127），结束	行号（0-7），
存放图片字模数组名	
*/
	//if(DHT11_Read_Data(&shidu,&wendu)==0);
	
	  OLED_DrawBMP(0,0,128,8,(u8 *)BMP1);
	  delay_ms(1000);	//延时1秒
	  delay_ms(1000);
	  delay_ms(1000);
	  OLED_Clear();	
   // OLED_ShowString(0,6,"www.usth.edu.cn");//显示字符串 6*8
   // OLED_ShowString(20,0,"STM32F103VE");	
/*在指定位置显示“单片机系统”
列坐标（0-127），行号（0-7），显示的汉字在取模数组中的顺序号 
*/			
    OLED_ShowCHinese(24,0,0);		
    OLED_ShowCHinese(40,0,1);	    
    OLED_ShowCHinese(56,0,2);		
    OLED_ShowCHinese(72,0,3);
    OLED_ShowCHinese(88,0,4);
		
		 OLED_ShowCHinese(24,3,5);	
		  OLED_ShowCHinese(40,3,6);	
		  OLED_ShowCHinese(56,3,7);	
		 OLED_ShowChar(72,3,'2')	;//8X16
		 OLED_ShowChar(80,3,'2')	;
		 OLED_ShowChar(88,3,'-')	;
		 OLED_ShowChar(96,3,'1')	;
		 OLED_ShowCHinese(48,6,8);	
		 OLED_ShowCHinese(64,6,9);	
		
		delay_ms(1000);
    delay_ms(1000);
	  delay_ms(1000);
    OLED_Clear();
	
	 while(1)
   {
    DHT11_Read_Data(&sd,&wd); //采集温湿度一次
		 
		if(time_flag==1)  //1秒OLED刷新一次
		{
			time_flag=0;
		TimeData=(RTC_GetCounter()+8*3600+29*60+54)%(24*3600);// 获取RTC计数器的值
		
		hour=	TimeData/3600;      //计算时分秒数值
		minute=	(TimeData%3600)/60;
		second=	 TimeData%60;	
		OLED_ShowCHinese(10,0,13);//在指定位置显示“当前运行时间：”
		OLED_ShowCHinese(28,0,14);	
		OLED_ShowCHinese(46,0,15);	
		OLED_ShowCHinese(64,0,16);	
		OLED_ShowCHinese(82,0,17);	
		OLED_ShowCHinese(100,0,18);	
		//OLED_ShowCHinese(118,0,11);	
			
	 
/*显示数值
//显示2个数字
//x,y :起点坐标	 
//num:数值(0~4294967295);	
//len :数字的位数			
//size:字体大小
//选择字体 16				
*/
		OLED_ShowNum(20,3,hour,2,16);	//在指定位置显示时分秒
		OLED_ShowChar(36,3,':')	;
	  OLED_ShowNum(44,3,minute,2,16);	
		OLED_ShowChar(60,3,':')	;
		OLED_ShowNum(68,3,second,2,16);		

/*显示温湿度数值
//显示2个数字
//x,y :起点坐标	 
//num:数值(0~4294967295);	
//len :数字的位数			
//size:字体大小
//选择字体 16				
*/		
OLED_ShowCHinese(0,6,10);    //温
OLED_ShowCHinese(16,6,12);   //度
OLED_ShowChar(32,6,':')	;	   //:
OLED_ShowNum(40,6,wd,2,16); //温度数值

OLED_ShowChar(56,6,' ')	;	     //半角空格
OLED_ShowChar(64,6,' ')	;	     //半角空格

OLED_ShowCHinese(72,6,11);	  //湿
OLED_ShowCHinese(88,6,12);    //度
OLED_ShowChar(104,6,':')	;	  //:
OLED_ShowNum(112,6,sd,2,16);		//湿度数值

	
		}	
   if(time_flag3s>=3) //3秒串口发送一次
	 {time_flag3s=0;
		printf("物联网24-2-黎明-当前环境相对湿度:%d%%\r\n",sd);
			delay_ms(100);
			printf("物联网24-2-黎明-当前环境温度:%d ℃\r\n",wd);
        printf("\r\n");	 
	 }
   		
    }	
}

