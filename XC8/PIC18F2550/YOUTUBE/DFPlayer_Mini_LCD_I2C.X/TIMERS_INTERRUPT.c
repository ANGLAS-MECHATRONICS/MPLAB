#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"
#include "ENCODER_ROT.h"
#include "UART.h"

void TMR0_Init(){ //tiempo para cada 5ms aprox para la lectura del encoder
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON  = 0x88; //configuro el registro sin preescaler
    //55536
    TMR0H  = 0xD8;
    TMR0L  = 0xF0;
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){

    //CODIGO PARA LEER UNA CADENA DE CARACTERES CON INTERRUPCION ya que sin interrupcion no pude logralo 
    //Colocar RCIE=1 para habilitar la interrupcion por recepcion de datos
    if(RCIF==1){ //Si llegaron datos entonces "RCIF=1" (buffer lleno)---------- Si no llegan datos "RCIF=0" (buffer vacio)    
        //RCIF=0; no es necesario clarear este bit ya que lo hace automaticamente (se clarea cuando se lee RCREG)     
        respDFPlayer[i]=UART_Read();
        //UART_Write_Chr(respDFPlayer[i]);
        i++;
        if(i==10)i=0;    
    }
    
    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0H = 0xD8;        //recargo el mismo valor: 55536
        TMR0L = 0xF0;
        //aqui entra el codigo 
        Encoder_Run();
    }
}
