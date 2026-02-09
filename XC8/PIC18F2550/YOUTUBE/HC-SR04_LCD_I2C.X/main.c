/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created el 06 de Junio de 2022, 11:03 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "LCD_I2C_16X2.h"
#include "HC-SR04.h"

char buff[16];
uint16_t distancia;

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    HC_SR04_Init();
    TMR0_Init();
    
    LCD_I2C_Init();  
    LCD_I2C_WriteText(0,0,"   PIC18F2550   ");
    LCD_I2C_WriteText(1,0,"SENSOR  HC-SR04 "); 
    __delay_ms(1500);
    LCD_I2C_ClearText();
      
    while(1){
        distancia = ObtenerDistancia();
        sprintf(buff,"Distancia= %2dcm",distancia);
        LCD_I2C_WriteText(0,0,buff);
        __delay_ms(500);             
    }     
}
