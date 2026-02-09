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
#include "KEYPAD_4X5.h"

#define ledEnable   LATBbits.LB7
#define buzzer      LATBbits.LB6

//BOTONES DE CONTROL
#define playerDown   PORTCbits.RC7
#define playerUp     PORTCbits.RC6
#define playerEnable PORTCbits.RC5
#define playerSave   PORTCbits.RC4

//SENSORES INFRARROJOS
//#define sensor1 PORTAbits.RA0
//#define sensor2 PORTAbits.RA1
//#define sensor3 PORTAbits.RA2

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

const uint16_t puntajeSensor[]={0, 400, 300, 100, 300, 400,
                                   600, 500,6000, 500, 600,
                                   800, 700, 200, 700, 800,
                                  1000, 900,3000, 900,1000};

//Funcion para hacer un toogle del pulsador enable
void buttonEnable(){  
    if(playerEnable == 0 && mem == 0){mem = 1;}
    if(playerEnable == 1 && mem == 1){ENABLE++;mem = 0;}
    if(ENABLE==1){     
        ENABLE=2;ledEnable=1;
        buzzer=1;__delay_ms(100);buzzer=0;
    }
    if(ENABLE==3){ENABLE=0;ledEnable=0;}    
}
//Funcion para hacer el pitido del buzzer al detectar una moneda
void buzzerOn(){ 
    buzzer=1;__delay_ms(10);
    buzzer=0;__delay_ms(10);
    __delay_ms(200);    
}


//Funcion para leer los sensores y sumar su puntaje establecido
void readSensor(uint8_t n, uint16_t s){
    buzzerOn();
    TM1637_2(puntajeSensor[s]);
    __delay_ms(1000);
    puntaje[n]+=puntajeSensor[s];
    TM1637_2(puntaje[n]);
    tecla=0;
}

//Funcion para hacer el pitido del buzzer al detectar una moneda
void buzzerSave(){ 
    buzzer=1;__delay_ms(200);buzzer=0;__delay_ms(200);
    buzzer=1;__delay_ms(200);buzzer=0;__delay_ms(200);
    buzzer=1;__delay_ms(200);buzzer=0;__delay_ms(200);    
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISBbits.RB6 = 0;
    TRISBbits.RB7 = 0;
    ledEnable=0;
    buzzer=0;
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB) 
    //TRIS_SW  = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    //TRIS_CLK = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
    TRISCbits.RC7 = 1;
    TRISCbits.RC6 = 1;
    
    //SENSORES INFRARROJOS
    //TRISAbits.RA0 = 1; //entrada
    //TRISAbits.RA1 = 1; //entrada
    Keypad4x5_Init();
    
    TM1637_Init_1(3);//brillo nivel de 0-7
    TM1637_Init_2(7);//brillo nivel de 0-7
    TM1637_Init_3(7);//brillo nivel de 0-7
    
    TM1637_Clear_1();
    TM1637_Clear_2();
    TM1637_Clear_3();
    
    TM1637_1(contPlayer); 
    TM1637_2(num2); 
    TM1637_3(num3);
    __delay_ms(10);
    
    while(1){
        if(!playerUp){
            buzzerOn();
            contPlayer++;
            if(contPlayer>20)contPlayer=20;//maximo volumen 30           
            TM1637_1(contPlayer);
            TM1637_2(0);
            TM1637_3(0);
        }
        
        if(!playerDown){
            buzzerOn();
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
            
            //if(sensor1){buzzerOn();puntaje[n]+=puntajeS1;TM1637_2(puntaje[n]);} 
            //if(sensor2){buzzerOn();puntaje[n]+=puntajeS2;TM1637_2(puntaje[n]);} 
            Keypad4x5();
            if(tecla==1)readSensor(n,1);     
            if(tecla==2)readSensor(n,2);
            if(tecla==3)readSensor(n,3);
            if(tecla==4)readSensor(n,4);
            if(tecla==5)readSensor(n,5);
            if(tecla==6)readSensor(n,6);
            if(tecla==7)readSensor(n,7);
            if(tecla==8)readSensor(n,8);
            if(tecla==9)readSensor(n,9);
            if(tecla==10)readSensor(n,10);
            if(tecla==11)readSensor(n,11);
            if(tecla==12)readSensor(n,12);
            if(tecla==13)readSensor(n,13);
            if(tecla==14)readSensor(n,14);
            if(tecla==15)readSensor(n,15);
            if(tecla==16)readSensor(n,16);
            if(tecla==17)readSensor(n,17);
            if(tecla==18)readSensor(n,18);
            if(tecla==19)readSensor(n,19);
            if(tecla==20)readSensor(n,20);
                       
            
            if(!playerSave){
                buzzerSave();
                __delay_ms(300);
                 TM1637_3(puntajeTotal[n]+=puntaje[n]);
                 TM1637_2(0);
                 ENABLE=0;
                 ledEnable=0;
                 puntaje[n]=0;                        
            } 
        }//end while(ENABLE==2) 
    }//end while(1)    
}//end void main(void)
