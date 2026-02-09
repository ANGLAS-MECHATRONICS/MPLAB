/*
 * File:   main.c
 * Author: PC
 *
 * Created on 20 de mayo de 2022, 04:14 PM
 */


#include <xc.h>
#include "config.h"

#define led PORTBbits.RB0

void main(void){
    //CMCONbits.CM = 0b111;
    TRISB=0;
    PORTB=0;
    
    while(1){
        PORTB=255;__delay_ms(500);
        PORTB=0;__delay_ms(500);
    
    }
    
}
