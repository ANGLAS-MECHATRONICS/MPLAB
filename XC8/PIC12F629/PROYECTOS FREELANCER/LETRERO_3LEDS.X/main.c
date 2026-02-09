/*
 * File:   main.c
 * Author: PC
 *
 * Created on 30 de agosto de 2022, 05:12 PM
 */

#include <xc.h>
#include <stdint.h>
#include "config.h"

#define L1 GPIO0
#define L2 GPIO1
#define L3 GPIO2

void EncenderTodo(){
    L1=1;L2=1;L3=1;   
}

void ApagarTodo(){
    L1=0;L2=0;L3=0;   
}

void Blink(uint8_t veces){
    for(uint8_t i=0;i<veces;i++){
        EncenderTodo();__delay_ms(1500);ApagarTodo();__delay_ms(250);
    }
}

void Barrido1_Lento(uint8_t veces){
    const uint16_t tiempo=170;
    
    for(uint8_t i=0;i<veces;i++){
        L1=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L3=1;__delay_ms(tiempo);

        L1=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L3=0;__delay_ms(tiempo);
    }     
}

void Barrido1_Rapido(uint8_t veces){
    const uint16_t tiempo=100;
    
    for(uint8_t i=0;i<veces;i++){
        L1=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L3=1;__delay_ms(tiempo);

        L1=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L3=0;__delay_ms(tiempo);
    }     
}

void Barrido2_Lento(uint8_t veces){
    const uint16_t tiempo=170;
    
    for(uint8_t i=0;i<veces;i++){
        L3=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L1=1;__delay_ms(tiempo);

        L3=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L1=0;__delay_ms(tiempo);
    }     
}

void Barrido2_Rapido(uint8_t veces){
    const uint16_t tiempo=100;
    
    for(uint8_t i=0;i<veces;i++){
        L3=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L1=1;__delay_ms(tiempo);

        L3=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L1=0;__delay_ms(tiempo);
    }     
}


void AbrirCerrar1(uint8_t veces){
    const uint16_t tiempo=100;
    for(uint8_t i=0;i<veces;i++){
        L1=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L3=1;__delay_ms(tiempo);

        L1=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L3=0;__delay_ms(tiempo);
        
        L3=1;__delay_ms(tiempo);
        L2=1;__delay_ms(tiempo);
        L1=1;__delay_ms(tiempo);

        L3=0;__delay_ms(tiempo);
        L2=0;__delay_ms(tiempo);
        L1=0;__delay_ms(tiempo);       
    }  
}

void main(void){
    CMCONbits.CM = 0b111;
    TRISIO = 0;
    GPIO = 0;

    while(1){
        Barrido1_Lento(4);
        Blink(2);
        Barrido1_Rapido(8);
        Blink(3); 
        AbrirCerrar1(8);
        Blink(2);   
        Barrido2_Lento(4);
        Blink(3);
        Barrido2_Rapido(8);
        Blink(2);
    }   
}
