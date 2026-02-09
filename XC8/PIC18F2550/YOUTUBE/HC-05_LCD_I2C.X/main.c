/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 09 de Abril de 2022, 09:33 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include <string.h> //strcmp
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "TIMERS_INTERRUPT.h"
#include "UART.h"

#define button PORTAbits.RA5
#define led LATCbits.LC0

//debe ser 18 y no 16 ya que la app envia los datos agregandole "\r" y "\n"
char buffer[18]; 
uint16_t cont=0;


void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    TRISAbits.RA5=1;
    TRISCbits.RC0 = 0;
    led=0;
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
       
    UART_Init(9600);
    LCD_I2C_Init(); 
    
    LCD_I2C_WriteText(0,0,"   PIC18F2550   ");
    LCD_I2C_WriteText(1,0,"BLUETOOTH HC-05 "); 
    __delay_ms(1500);
    LCD_I2C_ClearText();
    
    while(1){
        
//        if(UART_Available()>0){
//            UART_Read_Cadena(cadena,20);
//        }
        
        if(!strcmp(cadena, "encender")) led=1;
        if(!strcmp(cadena, "apagar")) led=0;
        
        cont++;
        sprintf(buffer,"CONT: %4i",cont);
        LCD_I2C_WriteText(0,0,buffer); 
        
        LCD_I2C_WriteText(1,0,cadena);
        
        if(button){
            __delay_ms(180);
            UART_Write_Text("MENSAJE ENVIADO DESDE UN PIC18F2550\n");
        }
        __delay_ms(200);
                  
    }     
}
