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

#include "LCD_I2C_16X2.h"
#include "ENCODER_ROT.h"
#include "TIMERS_INTERRUPT.h"
#include "UART.h"
#include "DFPlayer_Mini_MP3.h"

//Pulsadores para el control del modulo MP3
#define NEXT   PORTAbits.RA1
#define PREV   PORTAbits.RA2
#define MODE   PORTAbits.RA3
#define REPEAT PORTAbits.RA4
#define EQ     PORTAbits.RA5

char bufferVol[16];
uint8_t mem=0,suma=0;//variables para el pulsador del encoder (suma, variable de Play/Pause)
uint8_t contMode=0;  //contador para saber en que modo de reproduccion estamos
uint8_t contEQ=0;    //contador para saber en que equalizador estamos
int8_t volAnt;

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    TRISAbits.RA1 = 1;
    TRISAbits.RA2 = 1;
    TRISAbits.RA3 = 1;
    TRISAbits.RA4 = 1;
    TRISAbits.RA5 = 1;
    
    UART_Init(9600);
    TMR0_Init();      //inicio las configuraciones de los registros del TMR0
    Encoder_Init();
    LCD_I2C_Init(); 
    
    __delay_ms(1000); //tiempo de inicializacion del DFplayer 500-1500ms
 
    if(DFPlayer_Respuesta(TFCard_En_Linea,respDFPlayer)){ 
        LCD_I2C_WriteText(0,0,"TFCARD INSERTADA");
        LCD_I2C_WriteText(1,0,"mSD");contMode=0;
        LCD_I2C_WriteText(1,4,"NORM");contEQ=2;
        DFPlayer_Set_Volume(vol); //seteo el volumen inicial
        DFPlayer_Folder_Pista(2,1); //inicio reproduciendo el archivo 001 de la carpeta 02
    }else if(DFPlayer_Respuesta(U_Disk_En_Linea,respDFPlayer)){     
        LCD_I2C_WriteText(0,0,"U-DISK INSERTADA");
        LCD_I2C_WriteText(1,0,"USB");contMode=2;
        LCD_I2C_WriteText(1,4,"NORM");contEQ=2;
        DFPlayer_Set_Volume(vol); //seteo el volumen inicial
        DFPlayer_Folder_Pista(2,1); //inicio reproduciendo el archivo 001 de la carpeta 02
    }else{
        LCD_I2C_WriteText(0,0," INSERTE UNIDAD "); //si no hay ningun unidad insertada inicialmente, el modulo enviara comandos de error CMD=0x40 hasta q se inserte alguna unidad
        LCD_I2C_WriteText(1,0,"---");contMode=0;
        LCD_I2C_WriteText(1,4,"NORM");contEQ=2;        
        vol = 25; //volumen incial segun el datasheet es 30 pero en la practica me resulto 25
        DFPlayer_Folder_Pista(1,1); //inicio reproduciendo el archivo 001 de la carpeta 01
    }
    
      
    while(1){  
        //si envio los comando de 10bytes y el modulo responde correcta o incorrectamente entonces muestro los siguientes mensajes
        //if(DFPlayer_Respuesta(Envio_Cmd_Ok,respDFPlayer))   LCD_I2C_WriteText(1,12,"OK  ");
        //if(DFPlayer_Respuesta(Envio_Cmd_Error,respDFPlayer))LCD_I2C_WriteText(1,12,"ERROR");
        
        //si inserto una microSD muestro el siguiente mensaje
        if(DFPlayer_Respuesta(TFCard_Insertada,respDFPlayer)){
            __delay_ms(100); //delay necesario segun datasheet, es necesario esperar este tiempo luego de que insertes una unidad
            LCD_I2C_WriteText(0,0,"TFCARD INSERTADA");
            LCD_I2C_WriteText(1,0,"mSD");contMode=0;suma=0;}
        //si inserto un USB muestro el siguiente mensaje
        if(DFPlayer_Respuesta(U_Disk_Insertada,respDFPlayer)){ 
            __delay_ms(100);
            LCD_I2C_WriteText(0,0,"U-DISK INSERTADA");
            LCD_I2C_WriteText(1,0,"USB");contMode=2;suma=0;}
        //si retiro el USB o la microSD muestro el siguiente mensaje        
        if(DFPlayer_Respuesta(Inserte_TFCard,respDFPlayer) || DFPlayer_Respuesta(Inserte_U_Disk,respDFPlayer)){
            LCD_I2C_WriteText(0,0," INSERTE UNIDAD ");
            LCD_I2C_WriteText(1,0,"---");contMode=0;}
        ////////////////////////////////NEXT - PREV/////////////////////////////////////////////////
        if(NEXT==1){__delay_ms(150);DFPlayer_Next();} 
        if(PREV==1){__delay_ms(150);DFPlayer_Prev();}
        ////////////////////////////MODE//////////////////////////////////////////
        if(MODE==1){__delay_ms(150);contMode++;}
        switch(contMode){ //cambio a modo USB o mSD, delay necesario de 200ms segun datasheet al cambiar de modos
            case 1: contMode=2;DFPlayer_Mode(1);__delay_ms(200);LCD_I2C_WriteText(1,0,"USB");suma=0;break;
            case 3: contMode=0;DFPlayer_Mode(2);__delay_ms(200);LCD_I2C_WriteText(1,0,"mSD");suma=0;break;}
        ////////////////////////////EQUALIZADOR//////////////////////////////////////////
        if(EQ==1){__delay_ms(150);contEQ++;}
        switch(contEQ){
            case 1 : contEQ=2; DFPlayer_EQ(0);LCD_I2C_WriteText(1,4,"NORM");break;
            case 3 : contEQ=4; DFPlayer_EQ(1);LCD_I2C_WriteText(1,4,"POP ");break;
            case 5 : contEQ=6; DFPlayer_EQ(2);LCD_I2C_WriteText(1,4,"ROCK");break;
            case 7 : contEQ=8; DFPlayer_EQ(3);LCD_I2C_WriteText(1,4,"JAZZ");break; 
            case 9 : contEQ=10;DFPlayer_EQ(4);LCD_I2C_WriteText(1,4,"CLAS");break; 
            case 11: contEQ=0; DFPlayer_EQ(5);LCD_I2C_WriteText(1,4,"BASS");break;} 
        //////////////////////// VOLUMEN ////////////////////////////////////////
        if(volAnt != vol){
            if(volAnt - vol==1) DFPlayer_Volume_Down(); 
            else DFPlayer_Volume_Up();      
            sprintf(bufferVol,"%2i",vol);
            LCD_I2C_WriteText(1,9,bufferVol);           
            if(vol==0){DFPlayer_Volume_Down();volAnt = vol;}
            else{volAnt = vol;}}
        //////////// PLAY - PAUSE //////////////////////////////////////////////     
        if(SW == 0 && mem == 0){mem = 1;}
        if(SW == 1 && mem == 1){suma++;mem = 0;}
        if(suma==1){suma=2;DFPlayer_Play();}
        if(suma==3){suma=0;DFPlayer_Pause();}             
    }     
}
