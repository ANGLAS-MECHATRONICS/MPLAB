#ifndef TIMERS_INTERRUPT_H
#define	TIMERS_INTERRUPT_H

char i=0;             //iterador 
unsigned char respDFPlayer[10]; //arreglo para almacenar los 10bytes de respuesta del modulo DFPlayer

void TMR0_Init(void);
void __interrupt() interrupcion();//cada 5ms

#endif	/* TIMERS_INTERRUPT_H */

