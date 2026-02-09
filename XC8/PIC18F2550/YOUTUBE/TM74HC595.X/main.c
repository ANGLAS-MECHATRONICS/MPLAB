/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 04 de Marzo de 2022, 6:00 PM
 */
#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TM74HC595.h"

uint16_t numero=5600;

void TMR0_Init(){ //tiempo para cada 5ms para la multiplexacion del display
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON  = 0x88; //configuro el registro sin preescaler
    //55536
    TMR0H  = 0xD8;
    TMR0L  = 0xF0;
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    //INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 5ms

    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0H = 0xD8;        //recargo el mismo valor: 55536
        TMR0L = 0xF0;
        //aqui entra el codigo 
        TM74HC595(numero);
    }
}

void main(void) {
     
    ADCON1 = 0x0F;      //todos los pines del PORTA como digitales
    OSCCON = 0x72;      //oscilador interno a 8MHz
    TRISA  = 0b00000000;//configuro como salidas los pines del display TM74HC595
    TMR0_Init();
      
    while(1){ 
        
        numero++;
        __delay_ms(250);                
    }
}

