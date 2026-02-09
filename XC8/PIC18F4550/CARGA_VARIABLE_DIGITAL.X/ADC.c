#include <xc.h>
#include "config.h"
#include "ADC.h"

void ADC_Init(char Tad, char Fosc){ // 1/8mhz=0.125us
    ADCON1=0x0C; // AN0,AN1,AN2 
    //0.125us x Tad >0.8us ----> Tad > 6.4 -----> entonces Tad = 8;
    ADCON2bits.ACQT = Tad;  //bits de seleccion de tiempo de adquisicion A/D >0.8us
    //0.125us x 8 = 1us -----> 1us x Fosc > 2.45us -----> Fosc > 2.45 ----> entonces Fosc = 4;
    ADCON2bits.ADCS = Fosc; //bits de seleccion de reloj de conversion A/D  
    ADCON2bits.ADFM = 1;    //justificado ala derecha
}

unsigned int ADC_Read(unsigned char canal){
    unsigned int adc;
    ADCON0bits.CHS = canal;   //selecciono el canal
    __delay_us(10);           //le damos un tiempo de espera para no tener errores al leer el siguiente canal
    ADCON0bits.ADON = 1;      //habilito el modulo ADC
    ADCON0bits.GO_nDONE = 1;  //conversion en progreso
    while(ADCON0bits.GO_nDONE); //esperamos que termine la conversion
    adc = ((ADRESH<<8) | ADRESL);
    return adc;
}