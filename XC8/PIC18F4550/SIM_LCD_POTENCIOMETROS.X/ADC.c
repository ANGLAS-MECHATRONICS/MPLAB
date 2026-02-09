#include <xc.h>
#include "config.h"
#include "ADC.h"

void ADC_Init(char Tad, char Fosc){ // 1/5mhz=0.2us
    
    ADCON1bits.VCFG1 = 0; //Vref- a GND
    ADCON1bits.VCFG0 = 1; //Vref+ a AN3
    ADCON1bits.PCFG = 0b1101; //CANAL AN0 y AN1 habilitados 
    
    //0.2us x Tad >0.8us ----> Tad > 4 -----> entonces Tad = 6;
    //frecuencia de muestreo---- 0.2*TAD_6 = 1.2uS entonces FreqMuestreo=833KHz 
    //833kHz es la frecuencia maxima que se puede obtener ya que si aumento el Tad la frecuencia dismunuye
    ADCON2bits.ACQT = Tad;  //bits de seleccion de tiempo de adquisicion A/D >0.8us
    //0.2us x 8 = 1.6us -----> 1.6us x Fosc > 2.45us -----> Fosc > 1.53 ----> entonces Fosc = 2
    ADCON2bits.ADCS = Fosc; //bits de seleccion de reloj de conversion A/D  
    ADCON2bits.ADFM = 1;    //justificado ala derecha
}

unsigned int ADC_Read(unsigned char canal){
    unsigned int adc;
    ADCON0bits.CHS = canal;   //selecciono el canal
    //__delay_us(10);           //le damos un tiempo de espera para no tener errores al leer el siguiente canal
    ADCON0bits.ADON = 1;      //habilito el modulo ADC
    ADCON0bits.GO_nDONE = 1;  //conversion en progreso
    while(ADCON0bits.GO_nDONE); //esperamos que termine la conversion
    adc = ((ADRESH<<8) | ADRESL);
    return adc;
}