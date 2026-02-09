/*
 * File:   main.c
 * Author: PC
 *
 * Created on 30 de agosto de 2022, 05:12 PM
 */

#include <xc.h>
#include <stdint.h>
#include "config.h"

#define rele GPIO2

void main(void){
    CMCONbits.CM = 0b111;//desactivo comparadores analogicos para que funcionen como salidas digitales
    TRISIO = 0;//configuro todo el puerto como salida
    GPIO = 0;//inicia todo el puerto apagado
    
    __delay_ms(5500);
    
    rele = 1;
    __delay_ms(350);  
    rele = 0;
    
    while(1){

    }   
}
