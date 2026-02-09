/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 02 de Mayo de 2022, 07:39 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "UART.h"
#include "DFPlayer_Mini_MP3.h"

//Pulsadores para el control del modulo MP3
#define NEXT_ENTRADA   PORTAbits.RA0
#define SWITCH_ENTRADA PORTAbits.RA1
#define PREV_ENTRADA   PORTAbits.RA2

#define NEXT_FONDO     PORTAbits.RA3
#define SWITCH_FONDO   PORTAbits.RA4
#define PREV_FONDO     PORTAbits.RA5

#define NEXT_SALIDA    PORTCbits.RC1
#define SWITCH_SALIDA  PORTCbits.RC2
#define PREV_SALIDA    PORTCbits.RC4

#define BUSY           PORTBbits.RB0

#define MICROFONO      PORTCbits.RC5

#define led LATCbits.LATC0

int8_t  vol=30;
uint8_t flagSalida=0;
uint8_t audioEntrada=1; 
uint8_t audioFondo  =1;
uint8_t audioSalida =1;
uint8_t carpetaEntrada=1;//carpeta "01"
uint8_t carpetaFondo  =2;//carpeta "02" 
uint8_t carpetaSalida =3;//carpeta "03"

void play(uint8_t carpeta, uint8_t audio){   
    DFPlayer_Folder_Pista(carpeta,audio);
    DFPlayer_Play();
    __delay_ms(50);                 
    while(MICROFONO && !BUSY);
    DFPlayer_Pause();  
    __delay_ms(50);
}

uint8_t controlAudioNext(uint8_t audio){ 
    __delay_ms(150);
    audio++;
    DFPlayer_Next();
    __delay_ms(50);
    DFPlayer_Pause();
    __delay_ms(50);
    
    return audio;
}

uint8_t controlAudioPrev(uint8_t audio){ 
    __delay_ms(150);
    audio--;
    if(audio<1){   
        audio=1;             
    }else{
        DFPlayer_Prev();
        __delay_ms(50);
        DFPlayer_Pause();
        __delay_ms(50);
    }    
    return audio;
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    TRISAbits.RA0 = 1;
    TRISAbits.RA1 = 1;
    TRISAbits.RA2 = 1;
    
    TRISAbits.RA3 = 1;
    TRISAbits.RA4 = 1;
    TRISAbits.RA5 = 1;
    
    TRISCbits.RC1 = 1;
    TRISCbits.RC2 = 1;
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB)  
    UCONbits.USBEN  = 0; //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
    
    TRISBbits.RB0 = 1;
    
    TRISCbits.RC0 = 0;
    led=0;
    
    UART_Init(9600);
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
   
    __delay_ms(1000); //tiempo de inicializacion del DFplayer 500-1500ms
    //Verifico lectura TFCARD INSERTADA 
    if(DFPlayer_Respuesta(TFCard_En_Linea,respDFPlayer)){ 
        led=1; //TF CARD OK
        DFPlayer_Set_Volume(vol); //seteo el volumen inicial        
        __delay_ms(50);
        DFPlayer_Pause();
    }else{
        led=0; //TF CARD ERROR
        while(1);       
    }
       
    while(1){      
        /////////////////////// NEXT - PREV /////////////////////////
        if(NEXT_ENTRADA) audioEntrada=controlAudioNext(audioEntrada);
        if(PREV_ENTRADA) audioEntrada=controlAudioPrev(audioEntrada);

        if(NEXT_FONDO) audioFondo=controlAudioNext(audioFondo);
        if(PREV_FONDO) audioFondo=controlAudioPrev(audioFondo);        
        
        if(NEXT_SALIDA) audioSalida=controlAudioNext(audioSalida);
        if(PREV_SALIDA) audioSalida=controlAudioPrev(audioSalida);
        
        ////////////////// MICROFONO /////////////////////////////
        if(MICROFONO){
            /////////////////// ENTRADA //////////////////////////
            if(SWITCH_ENTRADA && !SWITCH_FONDO && !SWITCH_SALIDA){
                play(carpetaEntrada,audioEntrada);}
            /////////////////// FONDO ////////////////////////////
            if(!SWITCH_ENTRADA && SWITCH_FONDO && !SWITCH_SALIDA){
                play(carpetaFondo,audioFondo);} 
            /////////////////// SALIDA ///////////////////////////
            if(!SWITCH_ENTRADA && !SWITCH_FONDO && SWITCH_SALIDA){
                play(carpetaSalida,audioSalida);}           
            
            /////////////////// ENTRADA - FONDO /////////////////
            if(SWITCH_ENTRADA && SWITCH_FONDO && !SWITCH_SALIDA){
                play(carpetaEntrada,audioEntrada);
                play(carpetaFondo,audioFondo);}
            /////////////////// FONDO - SALIDA //////////////////           
            if(!SWITCH_ENTRADA && SWITCH_FONDO && SWITCH_SALIDA){
                play(carpetaFondo,audioFondo); 
                flagSalida=1;}
            /////////////////// ENTRADA -FONDO - SALIDA ////////           
            if(SWITCH_ENTRADA && SWITCH_FONDO && SWITCH_SALIDA){
                play(carpetaEntrada,audioEntrada);
                play(carpetaFondo,audioFondo);                   
                flagSalida=1;}              
        }//END if(MICROFONO)
        
        //PARA AUDIO DE SALIDA
        while(flagSalida==1){
            DFPlayer_Folder_Pista(carpetaSalida,audioSalida);
            DFPlayer_Play();
            __delay_ms(50);
            while(!BUSY); 
            flagSalida=0;
        }      
    }// END while(1)     
}//END void main()
