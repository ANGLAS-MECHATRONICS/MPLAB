/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef TM74HC595_ANGLAS_H
#define	TM74HC595_ANGLAS_H

#include <xc.h> // include processor files - each processor file is guarded.  
//////////////////////////////////////////////////////////////////////////////////
#define SH_CP PORTCbits.RC4   //SCLK O RELOJ
#define ST_CP PORTCbits.RC5   //RCLK O LATCH
#define DATA  PORTCbits.RC6   //DIO 

#define TRIS_SH_CP TRISCbits.TRISC4
#define TRIS_ST_CP TRISCbits.TRISC5
#define TRIS_DATA  TRISCbits.TRISC6
      

short cont1=0;
int numero=0;

void Init_Ports();
void datashift(unsigned short valor);
void dig(unsigned short digito);
void disp(unsigned short number);
void display_1();
void __interrupt() my_isr(void);
//////////////////////////////////////////////////////////////////////////////////

#endif	/* XC_HEADER_TEMPLATE_H */

