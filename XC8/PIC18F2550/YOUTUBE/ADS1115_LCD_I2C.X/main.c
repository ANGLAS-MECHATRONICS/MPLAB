/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 3 de febrero de 2022, 09:10 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "ADS1115.h"

#define led LATCbits.LATC0

float A0,A1,A2,A3;
char buffer_A0[16],buffer_A1[16],buffer_A2[16],buffer_A3[16];

void main(void) {
    ADCON1 = 0x0F; //todos los pines del PORTA como digitales
    OSCCON = 0x72; //oscilador interno a 8MHz
    TRISC=0;
    LATC=0;
    
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550");
    LCD_I2C_WriteText(1,0,"    ADS1115    ");
    __delay_ms(1000);
    LCD_I2C_ClearText();
    
    
    while(1){
        A0 = ADS1115_Read(0);
        sprintf(buffer_A0,"0:%5.0f",A0);
        LCD_I2C_WriteText(0,0,buffer_A0);
        
        A1 = ADS1115_Read(1);
        sprintf(buffer_A1,"1:%5.0f",A1);
        LCD_I2C_WriteText(1,0,buffer_A1);
 
        A2 = ADS1115_Read(2);
        sprintf(buffer_A2,"2:%5.0f",A2);
        LCD_I2C_WriteText(0,9,buffer_A2);
        
        A3 = ADS1115_Read(3);
        sprintf(buffer_A3,"3:%5.0f",A3);
        LCD_I2C_WriteText(1,9,buffer_A3); 
        
        if(A3<20000) led=1;
        else         led=0;
     
    }
      
}
