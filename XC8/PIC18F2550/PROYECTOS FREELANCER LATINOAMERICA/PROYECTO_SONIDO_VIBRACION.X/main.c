#include <xc.h>
#include "config.h"
#include "UART.h"

#define B         LATBbits.LATB0
#define G         LATBbits.LATB1
#define R         LATBbits.LATB2
#define sonido    PORTBbits.RB3
#define vibracion PORTBbits.RB4

void main(void) {
    OSCCON = 0x72; //oscilador interno a 8Mhz
    TRISB=0b00011000;
    LATB=0;  
    UART_Init(9600);
    
    while(1){
        
        if(sonido == 0 && vibracion == 0){
            R=1;
            B=1;
            G=1;
            UART_Write_Chr('A');
            __delay_ms(2000);
        }else{
            R=0;
            B=0;
            G=0;
        }
    }  
}
