#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#define PIN_SERVO LATCbits.LATC0

void VDelay_us(uint32_t time_us){ //esta funcion son delay_us pero a diferencia de la que viene en MPLAB esta deja introducir variables
      //64Mhz  time_us/=1      //Es importante elegir la opcion de acuerdo a los Mhz que trabaja el PIC
      //32Mhz  time_us/=2
      //16Mhz  time_us/=4
      //8Mhz   time_us/=8
      //4Mhz   time_us/=16
      time_us/=8;
      while(time_us--){
         NOP();            //Funcion de ensamblador "No operacion"
         NOP();
         NOP();
         NOP();
         NOP();
         NOP();
      }
}
void servoWrite(uint8_t grados){
    uint8_t i;
    uint32_t valor;
    const uint16_t minimo = 500;
    const uint16_t maximo = 2500; 
    
    valor =(((unsigned long)grados * (maximo-minimo))/180)+minimo;  

    for(i=0;i<50;i++){
       PIN_SERVO=1;
       VDelay_us(valor);
       PIN_SERVO=0;
       VDelay_us(20000-valor);
    }
}  
void main()
{
    OSCCON = 0x72;      //oscilador interno a 8MHz
    TRISCbits.RC0 = 0; //pin como salida
    
    while(1)
    {
        servoWrite(0);__delay_ms(2000);
        servoWrite(90);__delay_ms(2000);
        servoWrite(180);__delay_ms(2000);
           
    }
}