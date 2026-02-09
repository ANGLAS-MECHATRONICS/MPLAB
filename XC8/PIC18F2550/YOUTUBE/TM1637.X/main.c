/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 07 de Junio de 2022, 06:358 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "config.h"

#include "TM1637.h"

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    TM1637_Init(1);//brillo nivel de 0-7
    TM1637_Clear();
    
    TM1637_Dig_Num(0,5);__delay_ms(500);TM1637_Clear();
    TM1637_Dig_Num(1,6);__delay_ms(500);TM1637_Clear();
    TM1637_Dig_Num(2,7);__delay_ms(500);TM1637_Clear();
    TM1637_Dig_Num(3,8);__delay_ms(500);TM1637_Clear();
    __delay_ms(500);  
    
    TM1637_Dig_Num(0,5);__delay_ms(500);
    TM1637_Dig_Num(1,6);__delay_ms(500);
    TM1637_Dig_Num(2,7);__delay_ms(500);
    TM1637_Dig_Num(3,8);__delay_ms(500);
    __delay_ms(1000);
    TM1637_Numeros(1,2,3,4);
    __delay_ms(2000);
     
    while(1){
     
        for(uint16_t i=0;i<10000;i++){
            TM1637(i);
            __delay_ms(50);            
        } 
                 
    }     
}
