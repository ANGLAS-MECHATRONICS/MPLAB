/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 28 de septiembre de 2021, 06:11 PM
 */


#include <xc.h>
#include "config.h"
#include <stdio.h>  //para la funcion sprintf
#include "UART_HARD_RX_CARACTER.h"

char buffer_dato[10]; 
char dato;

void main(void) {
    OSCCON = 0x72;      //oscilador interno a 8Mhz
    TRISB  = 0;
    LATB   = 0;
    UART_Init(9600);
    UART_Write_Text("GIOVANNY ANGLAS\r\n");
    
    while(1){
        ///////////CODIGO PARA LEER UN SOLO CARACTER SIN INTERRUPCION///////////////////////////     
        //Aunque puede leer cadenas, recomiendo mandar solo 1 caracter, pero va depender de la
        //complejidad del proyecto, ya que al funcionar mas pines del pic veces interfieren
        if(RCIF){ // colocar "RCIE=0" y descomentar la interrupcion de RCIF para usar este codigo
            dato = UART_Read();             //leo el caracter
            sprintf(buffer_dato,"%c",dato); //compongo una cadena con el mismo dato y lo almaceno en un buffer
            UART_Write_Text(buffer_dato);   //mando el dato recibido para verificar que este funcionando bien
        }
        
        if(dato == 'A')LATBbits.LB0=1;
        if(dato == 'B')LATBbits.LB0=0;              
    }
}
