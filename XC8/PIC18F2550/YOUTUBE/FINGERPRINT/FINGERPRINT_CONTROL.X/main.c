/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 21 de Junio de 2022, 01:31 PM
 */

//En el video mostre la programacion con una LCD para este ejemplo, pero decidi quitarlo del main.c, del Fingerprint.h y 
//Fingerprint.c para no depender de una pantalla y usar solo el sensor con un par de leds
//Tambien elimine el I2C.h, I2C.c, LCD_I2C.h y el LCD_I2C.c ya que no usareos la LCD
//Recuerden que para el ejemplo de "FINGERPRINT_OPTIONS_LCD_I2C.X" si es necesario la LCD.

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "FINGERPRINT.h"
#include "UART.h"

#define ledAzul LATCbits.LC0
#define ledRojo LATCbits.LC1

void main(void) {
    ADCON1 = 0x0F;//todos los pines del PORTA,PORTB como digitales     
    TRISCbits.RC0=0;ledAzul=0;//declaro el pin como entrada e inicio apagado
    TRISCbits.RC1=0;ledRojo=0;//declaro el pin como entrada e inicio apagado
    
    INTCONbits.GIE  = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    
    Fingerprint_Init(57600);  
    ReadSysParameters();    
         
    while(1){   
        
        if(getFingerprintID()>0){        
            ledAzul=1;__delay_ms(3000);ledAzul=0;
        }else{      
            ledRojo=1;__delay_ms(3000);ledRojo=0;
        }
      
    }//end while(1)     
}//end void main


