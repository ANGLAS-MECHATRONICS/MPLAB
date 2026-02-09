/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 28 de febrero de 2022, 10:08 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "MCP4725.h"

#define button PORTAbits.RA5

float voltaje,dac=0,Vref=4.69;
char bufferVolt[16],bufferDac[16];

void TestVoltaje(){
    
    sprintf(bufferDac,"Dac : %4.0f",dac);
    LCD_I2C_WriteText(0,0,bufferDac);
    
    voltaje = dac*Vref/4095;
    sprintf(bufferVolt,"Volt: %2.2fV",voltaje);
    LCD_I2C_WriteText(1,0,bufferVolt); 
    
    while(button == 1);  
}

void main(void) {
    ADCON1 = 0x0F; //todos los pines del PORTA como digitales
    OSCCON = 0x72; //oscilador interno a 8MHz
    TRISA = 255;   //PORTA como entradas digitales
    LATA=0;
    
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550");
    LCD_I2C_WriteText(1,0,"    MCP4725    ");
    __delay_ms(1500);
    LCD_I2C_ClearText();
      
    while(1){        
        
        for(dac=0;dac<4096;dac+=15){
            MCP4725_Out((uint16_t)dac); // hago un cast: convierto la variable dac que es float a uint16_t para evitar el warning al momento de compilar
            TestVoltaje();}
        
        for(dac=4095;dac>0;dac-=15){
            MCP4725_Out((uint16_t)dac); 
            TestVoltaje();}
    }
      
}
