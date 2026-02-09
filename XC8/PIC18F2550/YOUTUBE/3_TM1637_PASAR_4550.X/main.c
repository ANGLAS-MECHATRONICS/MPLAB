/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 09 de Abril de 2022, 09:33 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "config.h"

#include "TM1637_1.h"
#include "TM1637_2.h"
#include "TM1637_3.h"

#define ledEnable   LATBbits.LB7

//BOTONES DE CONTROL
#define playerUp     PORTCbits.RC7
#define playerDown   PORTCbits.RC6
#define playerEnable PORTCbits.RC5
#define playerSave   PORTCbits.RC4

//SENSORES INFRARROJOS
#define sensor1 PORTCbits.RC2

uint8_t num1=0;
uint16_t num2=0;
uint16_t num3=0;
int8_t contPlayer=0;
uint8_t contEnable=0;

//variables para el pulsador del encoder
uint8_t mem=0;
uint8_t ENABLE=0;

//
uint16_t puntaje[100];
uint16_t puntajeJugador[100];
uint16_t puntajeTotal[100];

uint8_t n;

void buttonEnable(){  
    if(playerEnable == 1 && mem == 0){mem = 1;}
    if(playerEnable == 0 && mem == 1){ENABLE++;mem = 0;}
    if(ENABLE==1){ENABLE=2;ledEnable=1;}
    if(ENABLE==3){ENABLE=0;ledEnable=0;}    
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISBbits.RB6 = 0;
    TRISBbits.RB7 = 0;
    ledEnable=0;
    
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB) 
    //TRIS_SW  = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    //TRIS_CLK = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
    TRISCbits.RC7 = 1;
    TRISCbits.RC6 = 1;
    
    //SENSORES INFRARROJOS
    TRISCbits.RC2 = 1; //entrada
    
    TM1637_Init_1(2);//brillo nivel de 0-7
    TM1637_Init_2(2);//brillo nivel de 0-7
    TM1637_Init_3(2);//brillo nivel de 0-7
    
    TM1637_Clear_1();
    TM1637_Clear_2();
    TM1637_Clear_3();
    
    TM1637_1(contPlayer); 
    TM1637_2(num2); 
    TM1637_3(num3);
    __delay_ms(1000);
    
    while(1){
        if(playerUp){
            __delay_ms(200);
            contPlayer++;
            if(contPlayer>11)contPlayer=11;//maximo volumen 30           
            TM1637_1(contPlayer);
            TM1637_2(0);
            TM1637_3(0);
        }
        
        if(playerDown){
            __delay_ms(200);
            contPlayer--;
            if(contPlayer<1)contPlayer=1;  //minimo volumen 0        
            TM1637_1(contPlayer); 
            TM1637_2(0);
            TM1637_3(0);
        }  
        
        buttonEnable();
        puntajeJugador[n]=puntajeTotal[n];
        
        while(ENABLE==2){        
            n=contPlayer;
            TM1637_3(puntajeJugador[n]);
            buttonEnable();
            
            if(sensor1){   
                __delay_ms(200);
                puntaje[n]+=300;
                TM1637_2(puntaje[n]);
            }
            
            if(playerSave){
                __delay_ms(100);
                 TM1637_3(puntajeTotal[n]+=puntaje[n]);
                 TM1637_2(0);
                 ENABLE=0;
                 ledEnable=0;
                 puntaje[n]=0;                        
            } 
        }//end while(ENABLE==2) 
    }//end while(1)    
}//end void main(void)
