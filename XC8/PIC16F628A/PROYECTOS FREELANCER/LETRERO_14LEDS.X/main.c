/*
 * File:   main.c
 * Author: PC
 *
 * Created on 20 de mayo de 2022, 04:14 PM
 */

#include <xc.h>
#include <stdint.h>
#include "config.h"

#define L1  PORTAbits.RA1  
#define L2  PORTAbits.RA0
#define L3  PORTAbits.RA7
#define L4  PORTAbits.RA6   
#define L5  PORTBbits.RB7
#define L6  PORTBbits.RB6
#define L7  PORTBbits.RB5
#define L8  PORTBbits.RB4
#define L9  PORTBbits.RB0
#define L10 PORTBbits.RB1
#define L11 PORTBbits.RB2
#define L12 PORTBbits.RB3
#define L13 PORTAbits.RA4
#define L14 PORTAbits.RA3

void EncenderTodo(){
    L1=1;L2=1;L3=1;L4=1;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=1;L12=1;L13=1;L14=1;
}

void ApagarTodo(){
    L1=0;L2=0;L3=0;L4=0;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=0;L12=0;L13=0;L14=0;
}

void Barrido1_Lento(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        L1=1; __delay_ms(50);
        L2=1; __delay_ms(50);
        L3=1; __delay_ms(50);
        L4=1; __delay_ms(50);
        L5=1; __delay_ms(50);
        L6=1; __delay_ms(50);
        L7=1; __delay_ms(50);
        L8=1; __delay_ms(50);
        L9=1; __delay_ms(50);
        L10=1;__delay_ms(50);
        L11=1;__delay_ms(50);
        L12=1;__delay_ms(50);
        L13=1;__delay_ms(50);
        L14=1;__delay_ms(50);
       
        L1=0; __delay_ms(50);
        L2=0; __delay_ms(50);
        L3=0; __delay_ms(50);
        L4=0; __delay_ms(50);
        L5=0; __delay_ms(50);
        L6=0; __delay_ms(50);
        L7=0; __delay_ms(50);
        L8=0; __delay_ms(50);
        L9=0; __delay_ms(50);
        L10=0;__delay_ms(50);
        L11=0;__delay_ms(50);
        L12=0;__delay_ms(50);
        L13=0;__delay_ms(50);
        L14=0;__delay_ms(50);
    }     
}

void Barrido1_Rapido(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        L1=1; __delay_ms(20);
        L2=1; __delay_ms(20);
        L3=1; __delay_ms(20);
        L4=1; __delay_ms(20);
        L5=1; __delay_ms(20);
        L6=1; __delay_ms(20);
        L7=1; __delay_ms(20);
        L8=1; __delay_ms(20);
        L9=1; __delay_ms(20);
        L10=1;__delay_ms(20);
        L11=1;__delay_ms(20);
        L12=1;__delay_ms(20);
        L13=1;__delay_ms(20);
        L14=1;__delay_ms(20);
       
        L1=0; __delay_ms(20);
        L2=0; __delay_ms(20);
        L3=0; __delay_ms(20);
        L4=0; __delay_ms(20);
        L5=0; __delay_ms(20);
        L6=0; __delay_ms(20);
        L7=0; __delay_ms(20);
        L8=0; __delay_ms(20);
        L9=0; __delay_ms(20);
        L10=0;__delay_ms(20);
        L11=0;__delay_ms(20);
        L12=0;__delay_ms(20);
        L13=0;__delay_ms(20);
        L14=0;__delay_ms(20);
    }     
}

void Barrido2_Lento(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        L1=1; __delay_ms(20);
        L2=1; __delay_ms(20);
        L3=1; __delay_ms(20);
        L4=1; __delay_ms(20);
        L5=1; __delay_ms(20);
        L6=1; __delay_ms(20);
        L7=1; __delay_ms(20);
        L8=1; __delay_ms(20);
        L9=1; __delay_ms(20);
        L10=1;__delay_ms(20);
        L11=1;__delay_ms(20);
        L12=1;__delay_ms(20);
        L13=1;__delay_ms(20);
        L14=1;__delay_ms(20);
       
        L1=0; __delay_ms(20);
        L2=0; __delay_ms(20);
        L3=0; __delay_ms(20);
        L4=0; __delay_ms(20);
        L5=0; __delay_ms(20);
        L6=0; __delay_ms(20);
        L7=0; __delay_ms(20);
        L8=0; __delay_ms(20);
        L9=0; __delay_ms(20);
        L10=0;__delay_ms(20);
        L11=0;__delay_ms(20);
        L12=0;__delay_ms(20);
        L13=0;__delay_ms(20);
        L14=0;__delay_ms(20);
        /////////////////////////////////////
        L14=1;__delay_ms(20);
        L13=1;__delay_ms(20);
        L12=1;__delay_ms(20);
        L11=1;__delay_ms(20);
        L10=1;__delay_ms(20);
        L9=1; __delay_ms(20);
        L8=1; __delay_ms(20);
        L7=1; __delay_ms(20);
        L6=1; __delay_ms(20);
        L5=1; __delay_ms(20);
        L4=1; __delay_ms(20);
        L3=1; __delay_ms(20);
        L2=1; __delay_ms(20);
        L1=1; __delay_ms(20);
       
        L14=0;__delay_ms(20);
        L13=0;__delay_ms(20);
        L12=0;__delay_ms(20);
        L11=0;__delay_ms(20);
        L10=0;__delay_ms(20);
        L9=0; __delay_ms(20);
        L8=0; __delay_ms(20);
        L7=0; __delay_ms(20);
        L6=0; __delay_ms(20);
        L5=0; __delay_ms(20);
        L4=0; __delay_ms(20);
        L3=0; __delay_ms(20);
        L2=0; __delay_ms(20);
        L1=0; __delay_ms(20);
    }
}

void Barrido2_Rapido(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        L1=1; __delay_ms(10);
        L2=1; __delay_ms(10);
        L3=1; __delay_ms(10);
        L4=1; __delay_ms(10);
        L5=1; __delay_ms(10);
        L6=1; __delay_ms(10);
        L7=1; __delay_ms(10);
        L8=1; __delay_ms(10);
        L9=1; __delay_ms(10);
        L10=1;__delay_ms(10);
        L11=1;__delay_ms(10);
        L12=1;__delay_ms(10);
        L13=1;__delay_ms(10);
        L14=1;__delay_ms(10);
       
        L1=0; __delay_ms(10);
        L2=0; __delay_ms(10);
        L3=0; __delay_ms(10);
        L4=0; __delay_ms(10);
        L5=0; __delay_ms(10);
        L6=0; __delay_ms(10);
        L7=0; __delay_ms(10);
        L8=0; __delay_ms(10);
        L9=0; __delay_ms(10);
        L10=0;__delay_ms(10);
        L11=0;__delay_ms(10);
        L12=0;__delay_ms(10);
        L13=0;__delay_ms(10);
        L14=0;__delay_ms(10);
        /////////////////////////////////////
        L14=1;__delay_ms(10);
        L13=1;__delay_ms(10);
        L12=1;__delay_ms(10);
        L11=1;__delay_ms(10);
        L10=1;__delay_ms(10);
        L9=1; __delay_ms(10);
        L8=1; __delay_ms(10);
        L7=1; __delay_ms(10);
        L6=1; __delay_ms(10);
        L5=1; __delay_ms(10);
        L4=1; __delay_ms(10);
        L3=1; __delay_ms(10);
        L2=1; __delay_ms(10);
        L1=1; __delay_ms(10);
       
        L14=0;__delay_ms(10);
        L13=0;__delay_ms(10);
        L12=0;__delay_ms(10);
        L11=0;__delay_ms(10);
        L10=0;__delay_ms(10);
        L9=0; __delay_ms(10);
        L8=0; __delay_ms(10);
        L7=0; __delay_ms(10);
        L6=0; __delay_ms(10);
        L5=0; __delay_ms(10);
        L4=0; __delay_ms(10);
        L3=0; __delay_ms(10);
        L2=0; __delay_ms(10);
        L1=0; __delay_ms(10);
    }
}

void AbrirCerrar1_Lento(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        L1=0;L2=0;L3=0;L4=0;L5=0;L6=0;L7=1;L8=1;L9=0;L10=0;L11=0;L12=0;L13=0;L14=0;__delay_ms(120);
        L1=0;L2=0;L3=0;L4=0;L5=0;L6=1;L7=1;L8=1;L9=1;L10=0;L11=0;L12=0;L13=0;L14=0;__delay_ms(120);
        L1=0;L2=0;L3=0;L4=0;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=0;L12=0;L13=0;L14=0;__delay_ms(120);        
        L1=0;L2=0;L3=0;L4=1;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=1;L12=0;L13=0;L14=0;__delay_ms(120);
        L1=0;L2=0;L3=1;L4=1;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=1;L12=1;L13=0;L14=0;__delay_ms(120);
        L1=0;L2=1;L3=1;L4=1;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=1;L12=1;L13=1;L14=0;__delay_ms(120);
        L1=1;L2=1;L3=1;L4=1;L5=1;L6=1;L7=1;L8=1;L9=1;L10=1;L11=1;L12=1;L13=1;L14=1;__delay_ms(1200);
    
        L1=1;L2=1;L3=1;L4=1;L5=1;L6=1;L7=0;L8=0;L9=1;L10=1;L11=1;L12=1;L13=1;L14=1;__delay_ms(120);
        L1=1;L2=1;L3=1;L4=1;L5=1;L6=0;L7=0;L8=0;L9=0;L10=1;L11=1;L12=1;L13=1;L14=1;__delay_ms(120);
        L1=1;L2=1;L3=1;L4=1;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=1;L12=1;L13=1;L14=1;__delay_ms(120);        
        L1=1;L2=1;L3=1;L4=0;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=0;L12=1;L13=1;L14=1;__delay_ms(120);
        L1=1;L2=1;L3=0;L4=0;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=0;L12=0;L13=1;L14=1;__delay_ms(120);
        L1=1;L2=0;L3=0;L4=0;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=0;L12=0;L13=0;L14=1;__delay_ms(120);
        L1=0;L2=0;L3=0;L4=0;L5=0;L6=0;L7=0;L8=0;L9=0;L10=0;L11=0;L12=0;L13=0;L14=0;__delay_ms(120);    
    }   
}
 
void Blink(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        EncenderTodo();__delay_ms(2000);ApagarTodo();__delay_ms(350);
    }
}
void main(void){   
    CMCONbits.CM = 0b111;
    TRISA=0;TRISB=0;
    PORTA=0;PORTB=0;
    
    while(1){
        Barrido1_Lento(5);
        Blink(3);
        AbrirCerrar1_Lento(5);
        Blink(3);
        Barrido1_Rapido(8);
        Blink(4);
        Barrido2_Rapido(16);
        Blink(4);
     
    }   
}
