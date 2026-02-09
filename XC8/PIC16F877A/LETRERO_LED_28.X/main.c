/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 09 de Abril de 2022, 09:33 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "config.h"

#define mid(x) ((x/2)-1)

#define L1  PORTAbits.RA0
#define L2  PORTAbits.RA1
#define L3  PORTAbits.RA2
#define L4  PORTAbits.RA3

#define L5  PORTBbits.RB7
#define L6  PORTBbits.RB6
#define L7  PORTBbits.RB5
#define L8  PORTBbits.RB4
#define L9  PORTBbits.RB3
#define L10 PORTBbits.RB2
#define L11 PORTBbits.RB1
#define L12 PORTBbits.RB0

#define L13 PORTDbits.RD7
#define L14 PORTDbits.RD6
#define L15 PORTDbits.RD5
#define L16 PORTDbits.RD4

#define L17 PORTCbits.RC7
#define L18 PORTCbits.RC6
#define L19 PORTCbits.RC5
#define L20 PORTCbits.RC4

#define L21 PORTDbits.RD3
#define L22 PORTDbits.RD2

#define L23 PORTCbits.RC0
#define L24 PORTCbits.RC1
#define L25 PORTCbits.RC2
#define L26 PORTCbits.RC3

#define L27 PORTDbits.RD0
#define L28 PORTDbits.RD1

uint8_t numLeds=28;

uint8_t flags[28]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
////////////////////////////////////////////////////////////////////////////////
void ON__ALL(){
    for(uint8_t i=0; i<numLeds; i++)flags[i]=1;
}
////////////////////////////////////////////////////////////////////////////////
void OFF_ALL(){
    for(int8_t i=numLeds-1; i>=0; i--)flags[i]=0;
}
////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Inicio_Final(){
    for(uint8_t i=0; i<numLeds; i++){
        flags[i]=1;__delay_ms(50);
    }    
}
////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Final_Inicio(){
    for(int8_t i=numLeds-1; i>=0; i--){
        flags[i]=1;__delay_ms(50);
    }    
}
////////////////////////////////////////////////////////////////////////////////
void Apagando_Final_Inicio(){
    for(int8_t i=numLeds-1; i>=0; i--){
        flags[i]=0;__delay_ms(15);
    }    
}
////////////////////////////////////////////////////////////////////////////////
void Apagando_Inicio_Final(){
    for(uint8_t i=0; i<numLeds; i++){
        flags[i]=0;__delay_ms(15);
    }    
}
////////////////////////////////////////////////////////////////////////////////
void BlinkAll(uint8_t veces){
    for(uint8_t i=0; i<veces; i++){
       ON__ALL();__delay_ms(800);OFF_ALL();__delay_ms(200);
    }   
}
//////////////////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Medio_Extremos(){
    for(int8_t i=0; i<=numLeds/2; i++){         
        flags[mid(numLeds)-i]=1; flags[mid(numLeds)+(i+1)]=1;__delay_ms(50);  
    }    
}
////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Extremos_Medio(){
    for(int8_t i=numLeds/2; i>=0; i--){         
        flags[mid(numLeds)-i]=1; flags[mid(numLeds)+(i+1)]=1;__delay_ms(50);  
    }     
}
////////////////////////////////////////////////////////////////////////////////
void Apagando_Extremos_Medios(){
    for(int8_t i=numLeds/2; i>=0; i--){         
        flags[mid(numLeds)-i]=0; flags[mid(numLeds)+(i+1)]=0;__delay_ms(50);  
    }     
}
////////////////////////////////////////////////////////////////////////////////
void Apagando_Medios_Extremos(){
    for(int8_t i=0; i<=numLeds/2; i++){         
        flags[mid(numLeds)-i]=0; flags[mid(numLeds)+(i+1)]=0;__delay_ms(50);  
    }    
}
////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Medio_Extremos_1LED(){
    for(int8_t i=0; i<=numLeds/2; i++){         
        flags[mid(numLeds)-i]=1; flags[mid(numLeds)+(i+1)]=1;__delay_ms(8);OFF_ALL();          
    }      
}
////////////////////////////////////////////////////////////////////////////////
void Encendiendo_Extremos_Medio_1LED(){
    for(int8_t i=numLeds/2; i>=0; i--){         
        flags[mid(numLeds)-i]=1; flags[mid(numLeds)+(i+1)]=1;__delay_ms(8);OFF_ALL();  
    }     
}
////////////////////////////////////////////////////////////////////////////////
void Circulos(uint8_t veces){
    for(uint8_t i=0; i<veces; i++){ 
        Encendiendo_Medio_Extremos_1LED();
        Encendiendo_Extremos_Medio_1LED();
    }
}


void TMR0_Init(){
  OPTION_REG = 0x82;
  TMR0		 = 6;
  INTCON	 = 0xA0;
}

void __interrupt() interrupcion(){//cada 1ms
  if (TMR0IF){ 
    TMR0IF = 0;
    TMR0   = 6;
    //Enter your code here
    if(flags[0]) L1 =!L1; else L1=0;
    if(flags[1]) L2 =!L2; else L2=0;
    if(flags[2]) L3 =!L3; else L3=0; 
    if(flags[3]) L4 =!L4; else L4=0;
    if(flags[4]) L5 =!L5; else L5=0;
    if(flags[5]) L6 =!L6; else L6=0;
    if(flags[6]) L7 =!L7; else L7=0;
    if(flags[7]) L8 =!L8; else L8=0; 
    if(flags[8]) L9 =!L9; else L9=0;
    if(flags[9]) L10=!L10;else L10=0;
    if(flags[10])L11=!L11;else L11=0;
    if(flags[11])L12=!L12;else L12=0;
    if(flags[12])L13=!L13;else L13=0;
    if(flags[13])L14=!L14;else L14=0;
    if(flags[14])L15=!L15;else L15=0;
    if(flags[15])L16=!L16;else L16=0;
    if(flags[16])L17=!L17;else L17=0;
    if(flags[17])L18=!L18;else L18=0;
    if(flags[18])L19=!L19;else L19=0;
    if(flags[19])L20=!L20;else L20=0;
    if(flags[20])L21=!L21;else L21=0;
    if(flags[21])L22=!L22;else L22=0;
    if(flags[22])L23=!L23;else L23=0;
    if(flags[23])L24=!L24;else L24=0;
    if(flags[24])L25=!L25;else L25=0;
    if(flags[25])L26=!L26;else L26=0;
    if(flags[26])L27=!L27;else L27=0;
    if(flags[27])L28=!L28;else L28=0;       
  }
}


void main(void) {
    ADCON1 = 0b0110; //todo como digital
    TRISA = 0;TRISB = 0;TRISC = 0;TRISD = 0;   
    PORTA = 0;PORTB = 0;PORTC = 0;PORTD = 0; 
    TMR0_Init();
    
    while(1){
        Encendiendo_Inicio_Final();__delay_ms(5000);
        Apagando_Final_Inicio();
        BlinkAll(4);
        Encendiendo_Final_Inicio();__delay_ms(5000);
        Apagando_Inicio_Final();
        BlinkAll(4);
        
        for(int8_t i=0; i<2; i++){
            Encendiendo_Medio_Extremos();__delay_ms(5000);
            Apagando_Extremos_Medios();  
            Encendiendo_Extremos_Medio();__delay_ms(5000);
            Apagando_Medios_Extremos();            
        }

        BlinkAll(4);
        Circulos(10);
        BlinkAll(4);     
    }
}
