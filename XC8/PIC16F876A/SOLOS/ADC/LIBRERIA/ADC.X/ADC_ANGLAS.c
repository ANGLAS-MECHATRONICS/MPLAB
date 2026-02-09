/*
 * File:   ADC_ANGLAS.c
 * Author: Giovanny Anglas
 *
 * Created on 27 de mayo de 2020, 10:11 PM
 */

#include <xc.h>
#define _XTAL_FREQ 20000000

void ADC_Init(){                    // (Fosc/64)^-1 = 3.2uS (1.6uS segun datasheet)   
    ADCON0=0b10000001;              //ADCS1:ADCS0=10 --- GO/nDONE=0 no conversion --- ADON=1 adc ON
    ADCON1=0b11000000;}             //ADFM=1 jusificado derecha --- ADCS2=1 --- PCFG=0 all analogos   
    
unsigned int ADC_Read(unsigned char channel){       
    if(channel > 4)return 0;        //PIC16F876A tiene 5 entradas analogicas 
    ADCON0bits.CHS=channel;         //ADCON0 |= channel<<3; //seleccionamos el canal
    __delay_us(10);                 //le damos un tiempo de espera para no tener errores al leer el siguiente canal
    GO_nDONE = 1;                   //conversion en progreso
    while(GO_nDONE);                //se mantiene convirtiendo y cuando termina GO_nDONE pone a "0" 
    return ((ADRESH<<8)+ADRESL);}
