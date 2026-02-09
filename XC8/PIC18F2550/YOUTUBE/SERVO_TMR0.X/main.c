/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 21 de Marzo de 2022, 10:35 AM
 */
#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "SERVO_TMR0.h"

#define button1 PORTAbits.RA4
#define button2 PORTAbits.RA5

void TMR0_Init(){ 
    T0CON  = 0x80; //configuro el registro con preescaler 1:2             
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    //INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 20ms
    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        //aqui entra el codigo
        switch (servo_active){
          case 1: SERVO_1=!SERVO_1;signalServo(SERVO_1,pulse[0]);break;
          case 2: SERVO_2=!SERVO_2;signalServo(SERVO_2,pulse[1]);break;
          case 3: SERVO_3=!SERVO_3;signalServo(SERVO_3,pulse[2]);break;
          case 4: SERVO_4=!SERVO_4;signalServo(SERVO_4,pulse[3]);break; 
          case 5: SERVO_5=!SERVO_5;signalServo(SERVO_5,pulse[4]);break; 
          case 6: SERVO_6=!SERVO_6;signalServo(SERVO_6,pulse[5]);break;             
         }
        set_TMR0(TMR0_ini);                
    }
}


void main(void) {
     
    ADCON1 = 0x0F;      //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;      //oscilador interno a 8MHz
    
    TRISBbits.RB0 = 0; //pin como salida servo1
    TRISBbits.RB1 = 0; //pin como salida servo2
    TRISBbits.RB2 = 0; //pin como salida servo3
    TRISBbits.RB3 = 0; //pin como salida servo4
    TRISBbits.RB4 = 0; //pin como salida servo5
    TRISBbits.RB5 = 0; //pin como salida servo6
    
    TRISAbits.RA0 = 1; //pin como entrada
    TRISAbits.RA1 = 1; //pin como entrada
 
    TMR0_Init();
     
    while(1){ 
      
        servo1_write(0);  servo2_write(0);  servo3_write(0);  servo4_write(0);  servo5_write(0);  servo6_write(0);  __delay_ms(2000);
        servo1_write(90); servo2_write(90); servo3_write(90); servo4_write(90); servo5_write(90); servo6_write(90); __delay_ms(2000);
        servo1_write(180);servo2_write(180);servo3_write(180);servo4_write(180);servo5_write(180);servo6_write(180);__delay_ms(2000);       
    }
}

