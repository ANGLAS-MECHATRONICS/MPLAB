#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"
#include "UART.h"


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
        
    }
}
