#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "SERVO.h"

        /*
        * Formula para TMR0 como temporizador de 16 bits  
        * Tiempo = (4*1/Fosc)*(prescaler)*(65536-TMR0)
        * Despejando: TMR0 = 65536 - (Tiempo*Fosc)/(4*prescaler)
        * 
        * Tiempo = 3ms 
        * TMR0 = 65536 - (3ms*8MHz)/(4*1)
        * TMR0 = 59536  
        * 
        * Tiempo = 17ms 
        * TMR0 = 65536 - (17ms*8MHz)/(4*1)
        * TMR0 = 31536  
        *  
        * Para obtener 20ms 
        * 59536 + 31536 = 91072
        *              
        */  

uint32_t pulseTMR0(uint32_t Tiempo){//convierto los valores 0-3000 a 65535-59536 
    uint32_t valorTMR0;
    const uint32_t maximo = 65535; //0us 
    const uint32_t minimo = 59536; //3000us
    valorTMR0 = maximo - ((Tiempo*(maximo-minimo))/3000);  
    //valorTMR0 = 65535 - ((Tiempo*5999)/3000);  
    return valorTMR0; //retorno el valor a cargar al TMR0 para generar el Tiempo ingresado
}

void servomotor(uint8_t grados){//convierto los valores 0-180 a 500-2400us
    uint32_t valor;
    const uint32_t minimo = 500;  // 0 grados
    const uint32_t maximo = 2400; // 180 grados
    valor =(((uint32_t)grados * (maximo-minimo))/180)+minimo; 
    t = pulseTMR0(valor); //retorno el valor a cargar al TMR0 para generar los grados ingresados
}


void servoWrite(Servo servo, uint8_t grados){
    uint32_t valor;
    //servo.pinServo = servo;
    //servo.pulseMin = 500;
    //servo.pulseMax = 2400;
    valor =(((uint32_t)grados * (servo.pulseMax-servo.pulseMin))/180)+servo.pulseMin; 
    t = pulseTMR0(valor); //retorno el valor a cargar al TMR0 para generar los grados ingresados   
}

void servoTMR0(uint8_t pinServo, uint32_t t){
    if(pinServo){  
        pinServo = 1;
        TMR0 = (uint16_t)(91072-t);//recargo el mismo valor: 59536(3ms)                    
    }else{
        pinServo = 0;
        TMR0 = (uint16_t)t; //recargo el mismo valor: 31536(17ms)                         
    }     
}


