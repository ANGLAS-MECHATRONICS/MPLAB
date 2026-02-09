/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 21 de Junio de 2022, 11:47 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "R502A.h"
#include "UART.h"

#define led LATCbits.LC0

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales     
    TRISCbits.RC0=0;
    led=0;
    
    INTCONbits.GIE  = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    
    Fingerprint_Init(57600);
    
    if(!VfyPwd()){
        fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
        __delay_ms(1000);
        fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);
    }else{
        fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
        while(1);
    }
       
    ReadSysParameters();    
         
    while(1){   
        
        if(getFingerprintID()>0){        
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
            led=1;__delay_ms(3000);led=0;
            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);
        }else{      
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
            led=0;__delay_ms(3000);  
            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_RED,0);
        }
      
    }//end while(1)     
}//end void main


