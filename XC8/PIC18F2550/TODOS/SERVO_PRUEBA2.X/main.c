/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 04 de Marzo de 2022, 6:00 PM
 */
#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "FUNCION_MAP.h"

#define set_TMR0(x) {TMR0H=(x>>8); TMR0L=(x&0x00FF);}
#define start_TMR0 T0CONbits.TMR0ON=1;
//Debido a los retrasos introducidos en la llamada a la interrupción y a los cálculos previos 
//he comprobado que es más exacto inicializar el contador un poco más adelante de su valor
#define tc 25 //tiempo de correcion a agregar
#define pulseHigh(pulse)  (65536-pulse+tc) //(65536-pulse)+tc)
#define pulseLow(pulse)   (45536+pulse+tc) //(65536-(20000-pulse))+tc   
#define pulseMin 500 //us  
#define pulseMax 2500 //us 

#define SERVO_LINE LATCbits.LATC0


uint16_t TMR0_ini,pulse=pulseMin;    // in microsec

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
        SERVO_LINE = !SERVO_LINE;
        if (SERVO_LINE) TMR0_ini = (uint16_t)pulseHigh(pulse);
        else TMR0_ini= (uint16_t)pulseLow(pulse);                 
        set_TMR0(TMR0_ini);                         
    }                                            
}

void servo_1_write(uint8_t angle1)
{
   pulse = map(angle1, 0, 180, pulseMin, pulseMax);
}


void main(void) {
     
    ADCON1 = 0x0F;      //todos los pines del PORTA como digitales
    OSCCON = 0x72;      //oscilador interno a 8MHz
    
    TRISAbits.RA4 = 1; //pin como entrada
    TRISAbits.RA5 = 1; //pin como entrada
    
    TRISCbits.RC0 = 0; //pin como salida
 
    TMR0_Init();
   
    while(1){ 
        
        servo_1_write(0);
        __delay_ms(1000);
         servo_1_write(90);
        __delay_ms(1000);
         servo_1_write(180);
        __delay_ms(1000);       

        
        
        
        //if (button1==1) if (pulse<pulseMax) pulse++; // Increments pulse (max 2.1 msec)
        //if (button2==1) if (pulse>pulseMin) pulse--;  // Decrements pulse (min 0.5 msec)
 
//        if(button1==1){  
//            __delay_ms(1);
//            pulse++; 
//            if(pulse>=pulseMax)pulse=pulseMax;
//        } 
//        if(button2==1){  
//            __delay_ms(1);
//            pulse--; 
//            if(pulse<=pulseMin)pulse=pulseMin;
//        }   
        

   
                
    }
}

