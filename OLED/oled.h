#ifndef __OLED_H
#define __OLED_H

extern const unsigned char F6x8[][6];
extern const unsigned char F8X16[];
extern const char Hzk1[][32];
extern const unsigned char BMP1[];


#include "stm32f10x.h"

//-----------------OLED端口定义----------------  					   
#define OLED_PIN_D0     GPIO_Pin_4
#define OLED_PIN_D1     GPIO_Pin_5
#define OLED_PIN_RES    GPIO_Pin_6
#define OLED_PIN_DC     GPIO_Pin_7
#define OLED_PIN_CS     GPIO_Pin_10

#define OLED_PORT_D0    GPIOA
#define OLED_PORT_D1    GPIOA
#define OLED_PORT_RES   GPIOA
#define OLED_PORT_DC    GPIOA
#define OLED_PORT_CS    GPIOB

#define OLED_D0_L  GPIO_ResetBits(OLED_PORT_D0,OLED_PIN_D0);  //CLK
#define OLED_D0_H  GPIO_SetBits(OLED_PORT_D0,OLED_PIN_D0); 

#define OLED_D1_L  GPIO_ResetBits(OLED_PORT_D1,OLED_PIN_D1);  //DATA
#define OLED_D1_H  GPIO_SetBits(OLED_PORT_D1,OLED_PIN_D1); 

#define OLED_RES_L   GPIO_ResetBits(OLED_PORT_RES,OLED_PIN_RES);  //RST
#define OLED_RES_H   GPIO_SetBits(OLED_PORT_RES,OLED_PIN_RES);

#define OLED_DC_L    GPIO_ResetBits(OLED_PORT_DC,OLED_PIN_DC);  //数据和命令控制
#define OLED_DC_H    GPIO_SetBits(OLED_PORT_DC,OLED_PIN_DC);

#define OLED_CS_L    GPIO_ResetBits(OLED_PORT_CS,OLED_PIN_CS);  //片选
#define OLED_CS_H    GPIO_SetBits(OLED_PORT_CS,OLED_PIN_CS);

#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据
#define SIZE 16
#define XLevelL		0x00
#define XLevelH		0x10
#define Max_Column	128
#define Max_Row		64
#define	Brightness	0xFF 
#define X_WIDTH 	128
#define Y_WIDTH 	64	    						  

void OLED_GPIO(void);
void OLED_WR_Byte(u8 dat,u8 cmd);	    
void OLED_Display_On(void);
void OLED_Display_Off(void);	   							   		    
void OLED_Init(void);
void OLED_Clear(void);
void OLED_DrawPoint(u8 x,u8 y,u8 t);
void OLED_Fill(u8 x1,u8 y1,u8 x2,u8 y2,u8 dot);
void OLED_ShowChar(u8 x,u8 y,u8 chr);
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size);
void OLED_ShowString(u8 x,u8 y, u8 *p);	 
void OLED_Set_Pos(u8 x, u8 y);
void OLED_ShowCHinese(u8 x,u8 y,u8 no);
void OLED_DrawBMP(u8 x0, u8 y0,u8 x1, u8 y1,u8 BMP[]);
#endif  
	 



