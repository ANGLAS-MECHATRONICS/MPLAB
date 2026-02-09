#include <xc.h>
#include <stdio.h>
#include "config.h"
#include "lcd16x2.h"
#include "ADC.h"

float AN_0,AN_1;
char canal_1[16],canal_2[16];

void main(void) {
    LCD_Init(); //inicio el lcd
    ADC_Init(TAD_6,FOSC_2); //inicio el ADC con un Tad=6 
    
    while(1){
        AN_0 = ADC_Read(0)*3.0/1023.0;   //leo el canal 1 con vref de 3V
        sprintf(canal_1,"CANAL1 = %4.1fV",AN_0); //convierte el valor leido a texto
        LCD_XY(0,0); // fila 0, columna 0
        LCD_Cadena(canal_1);//imprimo el valor convertido, en el lcd
        
        AN_1 = ADC_Read(1)*3.0/1023.0;   //leo el canal 2 con vref de 3V
        sprintf(canal_2,"CANAL2 = %4.1fV",AN_1);//convierte el valor leido a texto
        LCD_XY(1,0); // fila 1, columna 0
        LCD_Cadena(canal_2);   //imprimo el valor convertido, en el lcd    
    }
}