/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 27 de mayo de 2020, 10:11 PM
 */


#include <xc.h>
#include "conf.h"
#include "ADC_ANGLAS.h"

#define ledAdc0 PORTBbits.RB0
#define ledAdc1 PORTBbits.RB1
#define ledAdc2 PORTBbits.RB2
#define ledAdc3 PORTBbits.RB3
#define ledAdc4 PORTBbits.RB4

unsigned int adc0,adc1,adc2,adc3,adc4;

void main(void) {  
    TRISA=0XFF;
    TRISB=0;
    PORTB=0;
    ADC_Init();
       
    while(1){
        adc0 =  ADC_Read(0);
        adc1 =  ADC_Read(1);
        adc2 =  ADC_Read(2);
        adc3 =  ADC_Read(3);
        adc4 =  ADC_Read(4);    
               
        if(adc0>=500)ledAdc0=1;
        else ledAdc0=0;
               
        if(adc1>=500)ledAdc1=1;
        else ledAdc1=0; 
        
        if(adc2>=500)ledAdc2=1;
        else ledAdc2=0;
               
        if(adc3>=500)ledAdc3=1;
        else ledAdc3=0;         
        
        if(adc4>=500)ledAdc4=1;
        else ledAdc4=0;     
    }
}
