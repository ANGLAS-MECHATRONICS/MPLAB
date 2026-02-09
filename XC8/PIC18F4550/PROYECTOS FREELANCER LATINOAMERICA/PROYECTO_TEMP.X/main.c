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
#include "DHT11.h"
#include "ADC.h"
#include "UART.h"
#include "FUNCION_MAP.h"

#define buzzer LATBbits.LATB3

uint8_t temp,hum;                     // creo dos variables para leer los datos de T° y H                                                                         //
char buffer[16];
char bufSend[16];
float gas;

void main(void) {
    //ADCON1 = 0x0F; 
    OSCCON = 0x72; //oscilador interno a 8MHz
    TRISB=0;
    LATB=0;
    
    UART_Init(9600);
    ADC_Init(TAD_8,FOSC_4);
    
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550");
    LCD_I2C_WriteText(1,0,"    ADS1115    ");
    __delay_ms(1000);
    LCD_I2C_ClearText();
    
    
    while(1){
        
        gas = map(ADC_Read(0),0,1023,0,100);
        
        Leer_DHT11(&temp,&hum);
        __delay_ms(1200);//tiempo necesario para volver a leer el DHT11
        
        sprintf(bufSend,"%d,",temp);
        UART_Write_Text(bufSend);
               
        sprintf(bufSend,"%d,",hum);
        UART_Write_Text(bufSend);
        
        sprintf(bufSend,"%i\n",(uint16_t)gas);
        UART_Write_Text(bufSend);
        
        if(gas>=15 && temp>=40){
            buzzer=1;
        }else{
            buzzer=0;
        }
    }   
}
