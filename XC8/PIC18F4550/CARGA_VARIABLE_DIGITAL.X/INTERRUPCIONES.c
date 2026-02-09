#include <xc.h>
#include "config.h"
#include "INTERRUPCIONES.h"
#include "ENCODER_ROT.h"

void Interrupt_Init(void){
    INTCONbits.GIE = 1;      //Habilito las interrupciones globales
    INTCONbits.INT0IF = 0;   //clareo la bandera de RB0/INT0
    INTCONbits.INT0IE = 1;   //habilito el pin RB0/INT0 para interrupcion 
    INTCON2bits.INTEDG0 = 0; //interrupcion por flanco de bajada  
}


