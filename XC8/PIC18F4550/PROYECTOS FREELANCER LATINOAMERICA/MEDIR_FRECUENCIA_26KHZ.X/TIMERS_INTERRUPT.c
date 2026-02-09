#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"

void TMR0_Init(void){ //tiempo para cada 1000ms
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON = 0x87; //configuro el registro sin preescaler
    TMR0H = 0x48;
    TMR0L = 0xE5;
    GIE = 1;      //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    TMR0IE = 1;   //habilito la interrupcion por TMR0(es los mismo INTCONbits.TMR0IE = 1)     
}

void TMR1_Init(void){ 
    T1CON = 0x01;// Timer1 activado, con preescalador 1:1, reloj del sistema
    INT2IE = 1;  // Habilita la interrupción externa INT2 (es lo mismo INTCON3bits.INT2IE = 1)
    GIE = 1;     //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    
    //No es necesario habilitar la interrupcion por TMR1 ya que el timer solo se está utilizando solo como un contador para medir el
    //tiempo entre los pulsos de la señal de frecuencia, y no estás interesado en que el Timer1 genere una interrupción cuando desborda.
    //TMR1IE = 1;   //habilito la interrupcion por TMR1 (es lo mismo PIE1bits.TMR1IE = 1)
}

