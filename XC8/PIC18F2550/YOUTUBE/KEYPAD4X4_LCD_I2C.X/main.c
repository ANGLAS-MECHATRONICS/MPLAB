/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 01 de Agosto de 2022, 03:46 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"
#include "LCD_I2C.h"
#include "KEYPAD_4X4.h"

#define led LATCbits.LATC0

uint8_t key; 
uint8_t num;
uint16_t cont=0;
char buffer[16];

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISCbits.RC0=0;  
    led=0;
    Keypad4x4_Init();
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550 ");
    LCD_I2C_WriteText(1,0,"  TECLADO 4X4   ");
    __delay_ms(1000);
    LCD_I2C_ClearText();
      
    while(1){
        key = Keypad4x4();
        num = key-48;
  
        if(key){               
            sprintf(buffer,"TECLA: %1c",key); 
            LCD_I2C_WriteText(0,0,buffer);

            sprintf(buffer,"NUM:%3i",num); 
            LCD_I2C_WriteText(0,9,buffer); 

            sprintf(buffer,"ASCII:%2i",key);
            LCD_I2C_WriteText(1,0,buffer);          
        }
         
        //if(key==0)led=1;    
        if(key=='4')led=1;
        if(key=='5')led=0;
        
        if(num==1)led=1;
        if(num==2)led=0;  
        
        cont++;
        sprintf(buffer,"%5i",cont);
        LCD_I2C_WriteText(1,11,buffer);       
    }     
}
