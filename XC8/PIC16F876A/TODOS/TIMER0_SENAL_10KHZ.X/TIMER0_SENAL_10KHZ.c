/*
 * File:   TIMER0_SENAL_10KHZ.c
 * Author: PC
 *
 * Created on 26 de abril de 2020, 06:17 PM
 */


#include "conf.h"
#define boton1 PORTBbits.RB0
#define senal  PORTBbits.RB2


void main(void) {
    TRISB = 0b00000001;
    PORTB = 0;
    OPTION_REGbits.T0CS = 0; // usa la fuente de reloj interno y funciona como temporizador
    OPTION_REGbits.PSA  = 0; // asigno el prescaler al timer0
    OPTION_REGbits.PS2  = 0; // prescaler de 8 -> 256*8*4*(1/20000000)) = 410us
    OPTION_REGbits.PS1  = 0;
    OPTION_REGbits.PS0  = 0;
    short hz=128;
    TMR0 = 0;
    
    
    
    while(1){
        
        // 128 9.76 Khz
        // 64 19.53 Khz
        // 32 39.06 Khz
        // 16 78.13 Khz
        // 8  156.26Khz
        
        if(TMR0&hz)senal=1;           
        else        senal=0;
        
        if(boton1){
            __delay_ms(150);
            hz=hz>>1;
            if(hz&0x04)hz=128;
        }

             
    }
    
}
