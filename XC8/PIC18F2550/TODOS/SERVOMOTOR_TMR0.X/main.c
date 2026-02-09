/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 04 de Marzo de 2022, 6:00 PM
 */
#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "ADC.h"
#include "FUNCION_MAP.h"
#include "SERVO.h"

#define _servo1 LATCbits.LATC0
#define _servo2 LATCbits.LATC1
#define _servo3 LATCbits.LATC2

#define button PORTAbits.RA5

uint8_t cont=0;
uint8_t grados1,grados2;

void TMR0_Init(){ 
    T0CON  = 0x88; //configuro el registro sin preescaler   
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    //INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 20ms
    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        //aqui entra el codigo       
        switch(flagServo){
            case 0:                                          break;
            case 1: _servo1 = !_servo1; servoTMR0(_servo1,t);break;
            case 2: _servo2 = !_servo2; servoTMR0(_servo2,t);break;
            case 3: _servo3 = !_servo3; servoTMR0(_servo3,t);break;
        }                    
    }
}

void VDelay_us(uint32_t time_us){ //esta funcion son delay_us pero a diferencia de la que viene en MikroC esta deja meter variables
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


void main(void) {
     
    //ADCON1 = 0x0F;      //todos los pines del PORTA como digitales
    OSCCON = 0x72;      //oscilador interno a 8MHz
    TRISAbits.RA5 = 1; //pin como entrada
    TRISCbits.RC0 = 0; //pin como salida
    TRISCbits.RC1 = 0; //pin como salida
    TRISCbits.RC2 = 0; //pin como salida
    
    TMR0_Init();
    
    ADC_Init(TAD_8,FOSC_4);
    
    Servo servo1 = {_servo1,500,2400};
    Servo servo2 = {_servo2,500,2400};
    Servo servo3 = {_servo3,500,2400};

   
    while(1){    
        
        //grados = map(ADC_Read(0),0,1023,0,180);
        //servomotor(0);
        //__delay_ms(100);
        
        grados1 = map(ADC_Read(0),0,1023,0,180);
        flagServo=1;servoWrite(servo1,grados1);
        
        //flagServo=1;servoWrite(servo1,0)  ;__delay_ms(1000);flagServo=0;
        //flagServo=2;servoWrite(servo2,0)  ;__delay_ms(1000);flagServo=0;

        //flagServo=1;servoWrite(servo1,180);__delay_ms(1000);flagServo=0;
        //flagServo=2;servoWrite(servo2,180);__delay_ms(1000);flagServo=0;
      

        /*
        if(button){
            __delay_ms(200);
            cont++;
        }
        
        switch(cont){
            case 0:                                          break;
            case 1:  flagServo=1;servoWrite(servo1,0)  ;__delay_ms(1000);flagServo=0;cont++;break;
            case 3:  flagServo=2;servoWrite(servo2,0)  ;__delay_ms(1000);flagServo=0;cont++;break;
            case 5:  flagServo=3;servoWrite(servo3,0)  ;__delay_ms(1000);flagServo=0;cont++;break;
            case 7:  flagServo=1;servoWrite(servo1,180);__delay_ms(1000);flagServo=0;cont++;break;
            case 9:  flagServo=2;servoWrite(servo2,180);__delay_ms(1000);flagServo=0;cont++;break;
            case 11: flagServo=3;servoWrite(servo3,180);__delay_ms(1000);flagServo=0;cont=0;break;
        }
        */
        
                
    }
}

