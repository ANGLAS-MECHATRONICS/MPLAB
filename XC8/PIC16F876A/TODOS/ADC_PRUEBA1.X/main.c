/*
 * File:   main.c
 * Author: PC
 *
 * Created on 27 de mayo de 2020, 04:19 PM
 */


#include <xc.h>
#include "conf.h"
int adc;

void main(void) {
    
    TRISA=1;
    TRISB=0;
    PORTB=0;
    
    ADCON1bits.ADFM  = 1;  //BIT7 ADCON1 //Justifica ala derecha los valores del ADC 
    
    //Configura los puertos analogicos y el voltaje de referencia que usaremos, solo AN0 
    ADCON1bits.PCFG3 = 1;  //BIT3 ADCON1
    ADCON1bits.PCFG2 = 1;  //BIT2 ADCON1
    ADCON1bits.PCFG1 = 1;  //BIT1 ADCON1
    ADCON1bits.PCFG0 = 0;  //BIT0 ADCON1
    
    ADCON1bits.ADCS2 = 0;  //BIT6 ADCON1 //Reloj para la conversion ADC Fosc/32 --> 1.6uS --- (1/(20Mhz/32))
    ADCON0bits.ADCS1 = 1;  //BIT7 ADCON0 //Reloj para la conversion ADC Fosc/32 --> 1.6uS
    ADCON0bits.ADCS0 = 0;  //BIT6 ADCON0 //Reloj para la conversion ADC Fosc/32 --> 1.6uS
    //Seleccionamos el canal AN0 
    ADCON0bits.CHS2  = 0;  //BIT5 ADCON0
    ADCON0bits.CHS1  = 0;  //BIT4 ADCON0
    ADCON0bits.CHS0  = 0;  //BIT3 ADCON0
    
    ADCON0bits.GO_DONE = 1; //BIT2 ADCON0 //bit de estado de la conversión A/D //conversion en progreso y se clarea automaticamente al terminar
    ADCON0bits.ADON    = 1; //BIT0 ADCON0 //bit de encendido de la conversión A/D//encendemos el ADC
    
    while(1){
        
        if(ADCON0bits.GO_DONE==0){//si la conversion termina, y se clarea solo,es decir GODONE=0
            ADCON0bits.GO_DONE=1; //empezamos nuevamente la conversion
            adc=ADRESH;
            adc=adc<<8;
            adc=adc+ADRESL;}
        
        if(adc>=500){
            PORTB=0X0F;}
        else{
            PORTB=0XF0;
        }
        
        
    }
   
}
