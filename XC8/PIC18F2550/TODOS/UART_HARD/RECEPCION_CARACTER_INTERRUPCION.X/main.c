/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 28 de septiembre de 2021, 06:11 PM
 */


#include <xc.h>
#include "config.h"
#include <stdio.h>  //para la funcion sprintf
#include "UART_HARD_RX_CARACTER_INT.h"

char buffer_dato[10]; 
char dato;

void __interrupt() interrupcion(){
    ///////////CODIGO PARA LEER UN SOLO CARACTER CON INTERRUPCION///////////////////////////     
    //Aunque puede leer cadenas, recomiendo mandar solo 1 caracter, pero va depender de la
    //complejidad del proyecto, ya que al funcionar mas pines del pic veces interfieren   
    //Colocar RCIE=1 para habilitar la interrupcion por recepcion de datos
    if(RCIF==1){ //Si llegaron datos entonces "RCIF=1" (buffer lleno)---------- Si no llegan datos "RCIF=0" (buffer vacio)    
        //RCIF=0; no es necesario clarear este bit ya que lo hace automaticamente (se clarea cuando se lee RCREG)
        dato = UART_Read();             //leo el caracter
        sprintf(buffer_dato,"%c",dato); //compongo una cadena con el mismo dato y lo almaceno en un buffer
        UART_Write_Text(buffer_dato);   //mando el dato recibido para verificar que este funcionando bien
    }
}
    
void main(void) {
    OSCCON = 0x72; //oscilador interno a 8Mhz
   
    GIE    = 1;    //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    PEIE   = 1;    //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC), en este caso UART   
    RCIE   = 1;    //habilitar la interrupcion por recepcion de datos
    
    TRISB  = 0;
    LATB   = 0;
    
    UART_Init(9600);
    UART_Write_Text("GIOVANNY ANGLAS\r\n");
    
    while(1){
        
        if(dato == 'A')LATBbits.LB0=1;
        if(dato == 'B')LATBbits.LB0=0;              
    }
}
