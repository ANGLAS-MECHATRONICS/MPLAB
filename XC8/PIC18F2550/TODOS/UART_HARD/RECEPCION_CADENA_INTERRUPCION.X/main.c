/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 28 de septiembre de 2021, 06:11 PM
 */


#include <xc.h>
#include "config.h"
#include <stdio.h>  //para la funcion "sprintf"
#include <string.h> //para la funcoin "strstr"
#include "UART_HARD_RX_CADENA_INT.h"

char buffer_dato[10]; 
char dato;
char cadena[20];

void __interrupt() interrupcion(){
    //CODIGO PARA LEER UNA CADENA DE CARACTERES CON INTERRUPCION ya que sin interrupcion no pude logralo 
    //Colocar RCIE=1 para habilitar la interrupcion por recepcion de datos
    if(RCIF==1){ //Si llegaron datos entonces "RCIF=1" (buffer lleno)---------- Si no llegan datos "RCIF=0" (buffer vacio)    
        //RCIF=0; no es necesario clarear este bit ya que lo hace automaticamente (se clarea cuando se lee RCREG)
        Uart_Read_Cadena(cadena,20);        
        UART_Write_Text(cadena);
    }
}
    
void main(void) {
    OSCCON = 0x72; //oscilador interno a 8Mhz
   
    GIE    = 1;    //Habilito las interrupciones gloabales (es los mismo INTCONbits.GIE = 1)
    PEIE   = 1;    //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC), en este caso UART   
     
    TRISB  = 0;
    LATB   = 0;
    
    UART_Init(9600);
    UART_Write_Text("GIOVANNY ANGLAS\r\n");
    
    while(1){
        
        if(strstr(cadena, "encender")) LATBbits.LB0=1;;
        if(strstr(cadena, "apagar"))   LATBbits.LB0=0;;
              
    }
}
