/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 03 de Noviembre de 2022, 03:18 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "MCP4131.h"

#define led LATCbits.LATC0
#define B1 PORTAbits.RA0
#define B2 PORTAbits.RA1
#define B3 PORTAbits.RA2
#define B4 PORTAbits.RA3

uint8_t mem=0,suma=0;//variables para el pulsador del encoder
uint8_t value;

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISA = 0b00001111;
    TRISCbits.RC0 = 0;
    led = 0;

    MCP4131_Init();
    
    value = MCP4131_Read();
    MCP4131_Write(value);
    
    while(1){  
        
        if(B2){
            if(value>=128){
                value=128; 
            }else{
                value++;
                MCP4131_Write(value);
                __delay_ms(200);                
            }
        }
  
        if(B1){
            if(value<=0){
                value=0; 
            }else{
                value--;
                MCP4131_Write(value);
                __delay_ms(200);                
            }
        }        

        if(B3){MCP4131_Decrement();__delay_ms(200);}
        if(B4){MCP4131_Increment();__delay_ms(200);}       
        
    }     
}

