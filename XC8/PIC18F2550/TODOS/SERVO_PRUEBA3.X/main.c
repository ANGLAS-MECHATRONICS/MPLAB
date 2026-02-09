/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 21 de Marzo de 2022, 10:35 AM
 */
#include <xc.h>
#include <stdint.h>
#include "config.h"

//Debido a los retrasos introducidos en la llamada a la interrupción y a los cálculos previos 
//he comprobado que es más exacto inicializar el contador un poco más adelante de su valor
#define tc 30 //tiempo de correcion a agregar
#define set_TMR0(x) {TMR0H=(x>>8); TMR0L=(x&0x00FF);}
#define slot   (20000/N_SERVO)   //Espacios de tiempo asignada a cada servo
 // Complementary (16 bits) of c_slot
#define pulseHigh(pulse)  (65536-pulse+tc)    //(65536-pulse)+tc)
#define pulseLow(pulse) (65536-slot+pulse+tc) //(65536-(slot-pulse))+tc



#define N_SERVO 3
#define SERVO_1 LATCbits.LATC0
#define pulseMin1 500   
#define pulseMax1 2400  

#define SERVO_2 LATCbits.LATC1
#define pulseMin2 500  
#define pulseMax2 2400 

#define SERVO_3 LATCbits.LATC2
#define pulseMin3 500 
#define pulseMax3 2400 

uint8_t servo_active=0;
uint16_t pulse[N_SERVO]={500,500,500};    // in microsec
uint16_t TMR0_ini;
uint8_t k=0;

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
    switch (servo_active)
     {
      case 0:
          SERVO_1=!SERVO_1;                  // Changes states of SERVO_0
          // if HIGH program pulse[0] delay, else // else (slot-pulse[0]) delay
          if (SERVO_1) TMR0_ini= (uint16_t)pulseHigh(pulse[0]);
          else {TMR0_ini= pulseLow(pulse[0]); servo_active++;}
        break;
      case 1:
          SERVO_2=!SERVO_2;
          if (SERVO_2) TMR0_ini= (uint16_t)pulseHigh(pulse[0]);
          else {TMR0_ini= pulseLow(pulse[1]); servo_active++; }
        break;
      case 2:
          SERVO_3=!SERVO_3;
          if (SERVO_3) TMR0_ini= (uint16_t)pulseHigh(pulse[0]);
          else {TMR0_ini= pulseLow(pulse[2]); servo_active=0; }
        break;
     }
     set_TMR0(TMR0_ini);                
    }
}

uint16_t mapServo(uint32_t x, uint32_t eMin, uint32_t eMax, uint32_t sMin, uint32_t sMax)
{
   return(uint16_t)((x-eMin)*(sMax-sMin)/(eMax-eMin)+sMin);
}

void servo_1_write(uint8_t angle){pulse[0] = mapServo(angle, 0, 180, pulseMin1, pulseMax1);}
void servo_2_write(uint8_t angle){pulse[1] = mapServo(angle, 0, 180, pulseMin2, pulseMax2);}
void servo_3_write(uint8_t angle){pulse[2] = mapServo(angle, 0, 180, pulseMin3, pulseMax3);}

void main(void) {
     
    //ADCON1 = 0x0F;      //todos los pines del PORTA como digitales
    OSCCON = 0x72;      //oscilador interno a 8MHz
    
    TRISCbits.RC0 = 0; //pin como salida
    TRISCbits.RC1 = 0; //pin como salida
    TRISCbits.RC2 = 0; //pin como salida
 
    TMR0_Init();
   
    while(1){ 
        
        servo_1_write(0);  servo_2_write(0);  servo_3_write(0);  __delay_ms(1000);
        servo_1_write(90); servo_2_write(90); servo_3_write(90); __delay_ms(1000);
        servo_1_write(180);servo_2_write(180);servo_3_write(180);__delay_ms(1000);           
    }
}

