#include <xc.h>
#include "config.h"
 
#define LCD_EN_Delay 500
#define LCD_DATA_PORT_D TRISD
#define LCD_RS_D TRISD0
#define LCD_EN_D TRISD1
#define RS RD0
#define EN RD1
#define D4 RD2
#define D5 RD3
#define D6 RD4
#define D7 RD5

void LCD_Init();
void LCD_Clear();
void LCD_CMD(unsigned char);
void LCD_DATA(unsigned char);
void LCD_Set_Cursor(unsigned char, unsigned char);
void LCD_Write_Char(char);
void LCD_Write_String(char*);
//////////////// PROGRAMA PRINCIPAL////////////////////////////////////////////////
void main(void) {
 
  LCD_Init();
  LCD_Clear();
  LCD_Set_Cursor(1,2);
  LCD_Write_String("LCD CON MPLAB");
  LCD_Set_Cursor(2,1);
  LCD_Write_String("CON UN PIC16F887");
  while(1)
  {
    
  }
  return;
}
///////////////////////////LIBRERIA DEL LCD////////////////////////////////////////
void LCD_DATA(unsigned char Data){ 
  if(Data & 1)D4 = 1;
  else        D4 = 0;
  
  if(Data & 2)D5 = 1;
  else        D5 = 0;
  
  if(Data & 4)D6 = 1;
  else        D6 = 0;
  
  if(Data & 8)D7 = 1;
  else        D7 = 0;
}

void LCD_CMD(unsigned char CMD){
  RS = 0;
  LCD_DATA(CMD);
  EN = 1;
  __delay_us(LCD_EN_Delay);
  EN = 0;
}

void LCD_Clear(){
  LCD_CMD(0);
  LCD_CMD(1);
}

void LCD_Set_Cursor(unsigned char r, unsigned char c){
  unsigned char Temp,Low4,High4;
  if(r == 1){
    Temp = 0x80 + c - 1;               
    High4 = Temp >> 4;
    Low4 = Temp & 0x0F;
    LCD_CMD(High4);
    LCD_CMD(Low4);
  }
  
  if(r == 2){
    Temp = 0xC0 + c - 1;
    High4 = Temp >> 4;
    Low4 = Temp & 0x0F;
    LCD_CMD(High4);
    LCD_CMD(Low4);
  }
}
void LCD_Init(){
  
  LCD_DATA_PORT_D = 0x00;
  LCD_RS_D = 0;
  LCD_EN_D = 0;
  
  LCD_DATA(0x00);
  __delay_ms(30);
  __delay_us(LCD_EN_Delay);
  LCD_CMD(0x03);
  __delay_ms(5);
  LCD_CMD(0x03);
  __delay_us(150);
  LCD_CMD(0x03);
  LCD_CMD(0x02);
  LCD_CMD(0x02);
  LCD_CMD(0x08);
  LCD_CMD(0x00);
  LCD_CMD(0x0C);
  LCD_CMD(0x00);
  LCD_CMD(0x06);
}

void LCD_Write_Char(char Data){
  char Low4,High4;
  Low4 = Data & 0x0F;
  High4 = Data & 0xF0;
  RS = 1;
  LCD_DATA(High4>>4);
  EN = 1;
  __delay_us(LCD_EN_Delay);
  EN = 0;
  __delay_us(LCD_EN_Delay);
  LCD_DATA(Low4);
  EN = 1;
  __delay_us(LCD_EN_Delay);
  EN = 0;
  __delay_us(LCD_EN_Delay);
}

void LCD_Write_String(char *str){
  int i;
  for(i=0;str[i]!='\0';i++)
    LCD_Write_Char(str[i]); 
}
