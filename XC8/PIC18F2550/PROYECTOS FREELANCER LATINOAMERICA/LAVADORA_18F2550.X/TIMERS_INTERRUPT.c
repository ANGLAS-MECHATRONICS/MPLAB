#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"

void TMR0_Init(){ //tiempo para cada 5ms
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON = 0x84; //configuro el registro sin preescaler
    //55536
    TMR0H = 0x0B;
    TMR0L = 0xDC;
    GIE = 1;      //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    //PEIE = 1;     //no es necesarioa ya q es el habilitador de interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    TMR0IE = 1;   //habilito la interrupcion por TMR0
}
