#include <xc.h>
#include "config.h"
#include "TMR0_CONT.h"

void TMR0_Init(){ //tiempo para cada 5ms
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON = 0X88; //configuro el registro sin preescaler
    //55536
    TMR0H = 0xD8;
    TMR0L = 0xF0;
    GIE = 1;      //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    //PEIE = 1;     //no es necesarioa ya q es el habilitador de interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    TMR0IE = 1;   //habilito la interrupcion por TMR0
}
