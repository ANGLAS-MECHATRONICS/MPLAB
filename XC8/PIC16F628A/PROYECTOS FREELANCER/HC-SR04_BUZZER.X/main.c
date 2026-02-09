#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "config.h"

#define led      PORTBbits.RB5
//#define buzzer   PORTBbits.RB1
#define PIN_TRIG PORTAbits.RA0   
#define PIN_ECHO PORTAbits.RA1

uint16_t distancia;
volatile int d;
uint16_t cont=0;

void __interrupt() interrupcion(){
    
    if(TMR0IF==1){               
       INTCONbits.TMR0IF=0; 
       TMR0 = 100;       
       
       if(distancia<=20){ 
           cont++;
           if(cont>=d){
              TMR0 = 100; 
              led=!led;
              cont=0;
           }          
       }else{
           cont=0;
           led=0;
       }
    }
}

uint16_t ObtenerDistancia(void){
    float distancia;
    uint16_t tiempo;  
    PIN_TRIG=1;
    __delay_us(10);
    PIN_TRIG=0;
    TMR1=0;
    while(PIN_ECHO==0);
    T1CONbits.TMR1ON=1;
    while(PIN_ECHO==1);
    T1CONbits.TMR1ON=0;  
    tiempo=TMR1;  
    distancia = tiempo*0.017/2;
    return (uint16_t)distancia/2.5;
}

void main(void){
    CMCONbits.CM = 0b111;
    TRISAbits.TRISA0=0;//salida
    TRISAbits.TRISA1=1;//entrada  
    TRISBbits.TRISB5=0;//salida
    //TRISBbits.TRISB1=0;//salida
    //buzzer=0;
    led=0;
    OPTION_REG = 0x84;
    TMR0	   = 100;
    INTCON	   = 0xA0;
    
    T1CON = 0x01; 
    TMR1 = 0;
    
    while(1){
        distancia = ObtenerDistancia();
        d=distancia*10;    
    }   
}
