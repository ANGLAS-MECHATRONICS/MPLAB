/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 03 de Abril de 2022, 5:39 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "UART.h"
#include "DFPlayer_Mini_MP3.h"

//Pulsadores para el control del modulo MP3
#define ENTRADA_NEXT   PORTAbits.RA0
#define ENTRADA_PREV   PORTAbits.RA1

#define MODE   PORTAbits.RA2
#define REPEAT PORTAbits.RA3

#define EQ     PORTAbits.RA4
#define PLAY   PORTAbits.RA5

#define led LATCbits.LATC0

int8_t vol=10;

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    TRISAbits.RA0 = 1;
    TRISAbits.RA1 = 1;
    TRISAbits.RA2 = 1;
    TRISAbits.RA3 = 1;
    TRISAbits.RA4 = 1;
    TRISAbits.RA5 = 1;
    
    TRISCbits.RC0 = 0;
    led=0;
    
    UART_Init(9600);
    TMR0_Init();      //inicio las configuraciones de los registros del TMR0
   
    __delay_ms(1000); //tiempo de inicializacion del DFplayer 500-1500ms
    //TFCARD INSERTADA - mSD - EQ_NORM
    if(DFPlayer_Respuesta(TFCard_En_Linea,respDFPlayer)){ 
        led=1;
        DFPlayer_Set_Volume(vol); //seteo el volumen inicial
        DFPlayer_Folder_Pista(2,1); //inicio reproduciendo el archivo 001 de la carpeta 02
    }else{
        led=0;
        while(1);       
    }
    
      
    while(1){  
        //si envio los comando de 10bytes y el modulo responde correcta o incorrectamente entonces muestro los siguientes mensajes
        //if(DFPlayer_Respuesta(Envio_Cmd_Ok,respDFPlayer))   LCD_I2C_WriteText(1,12,"OK  ");
        //if(DFPlayer_Respuesta(Envio_Cmd_Error,respDFPlayer))LCD_I2C_WriteText(1,12,"ERROR");
               
        ////////////////////////////////NEXT - PREV/////////////////////////////////////////////////
        if(ENTRADA_NEXT==1){__delay_ms(150);DFPlayer_Next();} 
        if(ENTRADA_PREV==1){__delay_ms(150);DFPlayer_Prev();}
            
         
    }     
}
