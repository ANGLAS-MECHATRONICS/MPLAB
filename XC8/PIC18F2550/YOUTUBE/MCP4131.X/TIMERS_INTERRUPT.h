#ifndef TIMERS_INTERRUPT_H
#define	TIMERS_INTERRUPT_H

char i=0;             //iterador 
unsigned char respSPI[2]; //arreglo para almacenar los 10bytes de respuesta del modulo DFPlayer

void __interrupt() interrupcion();//cada 5ms

#endif	/* TIMERS_INTERRUPT_H */

