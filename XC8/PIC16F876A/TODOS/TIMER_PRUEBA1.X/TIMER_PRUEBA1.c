/*
 * File:   TIMER_PRUEBA1.c
 * Author: PC
 *
 * Created on 23 de abril de 2020, 10:35 PM
 */
#include <xc.h>
#include "Fuses_conf.h"

#define led1 PORTBbits.RB0

unsigned long cont1=0;




void main(void) {

    /*CMCON = 0X07;
    ADCON1 = 0X07;
    TRISB=0;
    PORTB=0;*/
    
    TRISC = 0;
    PORTC = 0;
    
    INTCONbits.GIE    = 1;          //habilito todas las interrupciones
    INTCONbits.PEIE   = 1;          //habilita todas las interrupciones por perifericos
    INTCONbits.TMR0IE = 1;          //habilito la interrupcion por desbordamiento del TMR0
    INTCONbits.TMR0IF = 0;          //limpio la bandera del TMR0
    ei();
    
        
    OPTION_REGbits.T0CS = 0; //reloj interno y funciona como temporizador
    OPTION_REGbits.T0SE = 0;
    OPTION_REGbits.PSA  = 0; //prescaler asignado al TMR0
    OPTION_REGbits.PS2  = 1;
    OPTION_REGbits.PS1  = 1;
    OPTION_REGbits.PS0  = 1;
    
    
    
    while(1){
        
        led1 = 1;
      }
}

void interrupt ISR(){

}