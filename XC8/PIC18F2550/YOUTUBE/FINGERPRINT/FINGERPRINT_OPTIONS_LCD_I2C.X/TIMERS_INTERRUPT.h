#ifndef TIMERS_INTERRUPT_H
#define	TIMERS_INTERRUPT_H

uint8_t posDatosRX=0;        //posicion de los datos de recepcion del UART en el arreglo "respFingerprint"
uint8_t respFingerprint[28]; //arreglo para almacenar los bytes de respuesta del fingerprint
void __interrupt() interrupcion();//interrupcion por recepcion de datos por UART

#endif	/* TIMERS_INTERRUPT_H */

