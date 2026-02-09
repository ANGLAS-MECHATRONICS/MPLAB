#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"
#include "UART.h"


void __interrupt() interrupcion(){

    if(UART_Available()>0){
        respFingerprint[posDatosRX]=UART_Read();
        posDatosRX++; 
    }
 
}
