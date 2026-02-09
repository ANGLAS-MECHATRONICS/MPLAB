/*
 * File:   TM74HC595_INTERRUPT.X.c
 * Author: Giovanny Anglas
 *
 * Created on 20 de abril de 2020, 02:21 PM
 */
#include <xc.h>
#include"conf.h"
#include "TM74HC595_ANGLAS.h"

void main(void) {
    
    CMCON = 0X07;            //apago comparadores    
    ADCON1 = 0b1110;           //todos los pines del puerto A como I/0  
    TRISA = 0b00000000;
    TRISB = 0b00000011;
    PORTA = 0;
    PORTB = 0;
    
    Init_Ports();
    
    numero=1584;
    
    while(1){
        
        numero++;
        __delay_ms(50);
        
              
              
        
        
              
    }
    
   
}

