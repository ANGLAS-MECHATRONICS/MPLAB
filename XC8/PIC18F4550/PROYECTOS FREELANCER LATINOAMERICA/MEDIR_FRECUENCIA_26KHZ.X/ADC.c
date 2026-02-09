#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "ADC.h"

void ADC_Init(uint8_t Tad, uint8_t Fosc, uint8_t ANALOG_PINS){ // 1/8mhz=0.125us
    ADCON1=ANALOG_PINS; // PINES ANALOGICOS
    //0.125us x Tad >0.8us ----> Tad > 6.4 -----> entonces Tad = 8;
    ADCON2bits.ACQT = Tad;  //bits de seleccion de tiempo de adquisicion A/D >0.8us
    //0.125us x 8 = 1us -----> 1us x Fosc > 2.45us -----> Fosc > 2.45 ----> entonces Fosc = 4;
    ADCON2bits.ADCS = Fosc; //bits de seleccion de reloj de conversion A/D  
    ADCON2bits.ADFM = 1;    //justificado ala derecha
}

uint16_t ADC_Read(uint8_t canal){
    uint16_t adc;
    ADCON0bits.CHS = canal;   //selecciono el canal
    __delay_us(10);           //le damos un tiempo de espera para no tener errores al leer el siguiente canal
    ADCON0bits.ADON = 1;      //habilito el modulo ADC
    ADCON0bits.GO_nDONE = 1;  //conversion en progreso
    while(ADCON0bits.GO_nDONE); //esperamos que termine la conversion
    adc = (uint16_t)((ADRESH<<8) | ADRESL);
    return adc;
}