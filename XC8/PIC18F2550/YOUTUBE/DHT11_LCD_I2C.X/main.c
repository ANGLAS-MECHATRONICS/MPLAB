/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 19 de marzo de 2022, 11:15 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "DHT11.h"


uint8_t temp,hum;                     // creo dos variables para leer los datos de T° y H                                                                         //
char buffer[16];
uint16_t cont=0;

void TMR0_Init(){ //tiempo para cada 1ms aprox para la lectura del encoder
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON  = 0xC2; //configuro el registro sin preescaler
    TMR0L  = 0x06;
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    //INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 1ms

    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0L = 0x06;
        //aqui entra el codigo
        cont++;
        if(cont==1200){
            cont=0;
            Leer_DHT11(&temp,&hum);
        }
    }
}

void main(void) {
    ADCON1 = 0x0F; 
    OSCCON = 0x72; //oscilador interno a 8MHz
   
    TMR0_Init();      //inicio las configuraciones de los registros del TMR0
    
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550");
    LCD_I2C_WriteText(1,0,"     DHT11     ");
    __delay_ms(1500);
    LCD_I2C_ClearText();
      
    while(1){
                   
        sprintf(buffer,"TEMPERATURA: %dC",temp);
        LCD_I2C_WriteText(0,0,buffer);
               
        sprintf(buffer,"HUMEDAD    : %d%%",hum);
        LCD_I2C_WriteText(1,0,buffer);
               
    }   
}
