/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 04 de Marzo de 2022, 03:23 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"

#define led LATCbits.LATC0

uint16_t contInt=0;
float contFloat=0.0;
char bufferContInt[16],bufferContFloat[16];

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz

    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550 ");      
    LCD_I2C_WriteText(1,0,"  LCD 16x2 20x4 ");
    //LCD_I2C_WriteText(2,0,"PROBANDO DISPLAY LCD");
    //LCD_I2C_WriteText(3,0,"20X4 DISPLAY LCD LCD");
    __delay_ms(2000);
    LCD_I2C_ClearText();
      
    while(1){          

        contInt++;
        sprintf(bufferContInt,"INT  : %d",contInt);
        LCD_I2C_WriteText(0,0,bufferContInt);
             
        contFloat+=0.1;
        sprintf(bufferContFloat,"FLOAT: %4.2f",contFloat);
        LCD_I2C_WriteText(1,0,bufferContFloat);
        
        __delay_ms(100);
    }     
}
