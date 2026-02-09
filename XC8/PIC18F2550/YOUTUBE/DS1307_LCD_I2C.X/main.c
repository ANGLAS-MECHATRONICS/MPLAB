/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 21 de marzo de 2022, 11:38 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "DS1307.h"

uint8_t hor,min,seg,dia,mes,ano;   //variable para almacenar seg,min,hor,dia,mes,año
char buffer[16];

void main(void) {
    ADCON1 = 0x0F; //desactivo todas las entradas analogicas para que trabajen como pines de entrada y salida
    OSCCON = 0x72; //oscilador interno a 8MHz
    
    LCD_I2C_Init();
    
    //escribirRTC(19,26,00,21,3,22);     //Una vez establecida la hora, comentar esta linea para no volver a establecer la hora
    
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550 ");
    LCD_I2C_WriteText(1,0,"   RTC DS1307   ");
    __delay_ms(1500);
    LCD_I2C_ClearText();
      
    while(1){
        
        leerRTC(&hor,&min,&seg,&dia,&mes,&ano);
        
        LCD_I2C_WriteText(0,0,"HORA : ");
        sprintf(buffer,"%2d:",hor);LCD_I2C_WriteText(0,7,buffer);  
        sprintf(buffer,"%2d:",min);LCD_I2C_WriteText(0,10,buffer);   
        sprintf(buffer,"%2d",seg) ;LCD_I2C_WriteText(0,13,buffer); 
        
        LCD_I2C_WriteText(1,0,"FECHA: ");
        sprintf(buffer,"%2d/",dia);LCD_I2C_WriteText(1,7,buffer);
        sprintf(buffer,"%2d/",mes);LCD_I2C_WriteText(1,10,buffer);  
        sprintf(buffer,"%2d",ano) ;LCD_I2C_WriteText(1,13,buffer);                
    }   
}
