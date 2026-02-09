#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TIMERS_INTERRUPT.h"
#include "MCP4131.h"
#include "SPI.h"


void __interrupt() interrupcion(){

    //CODIGO PARA LEER UNA CADENA DE CARACTERES CON INTERRUPCION ya que sin interrupcion no pude logralo 
    //Colocar RCIE=1 para habilitar la interrupcion por recepcion de datos
    if(SSPIF==1){ //Si llegaron datos entonces "RCIF=1" (buffer lleno)---------- Si no llegan datos "RCIF=0" (buffer vacio)    
        //RCIF=0; no es necesario clarear este bit ya que lo hace automaticamente (se clarea cuando se lee RCREG)     
        SSPIF=0; 
        respSPI[i]=SPI_Rx();   
        i++;
        if(i==2)i=0;
    }
    
}
