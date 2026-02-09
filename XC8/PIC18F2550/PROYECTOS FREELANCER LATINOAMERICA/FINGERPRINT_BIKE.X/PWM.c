#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "PWM.h"

void PWM_Init(){
    TRISCbits.RC2 = 0; //configuro pin PWM1 como salida
    TRISCbits.RC1 = 0; //configuro pin PWM2 como salida   
    //PR2 = (PeriodoPWM/(4*(1/Fosc)*prescalerTMR2))-1
    // PeriodoPWM = 20us, PeriodoPWM = 1/Fpwm=  = 1/50kHz, Fosc=48000000, prescalerTMR2=1
    //PR2 = (20us/(4*(1/48000000)*1))-1
    PR2 = 239;//cargo el registro PR2 con el valor calculado PR2=39 para generar una Frecuencia del PWM de 50kHz  
    //configuro los registros del TIMER2
    //los postscaler del TIMER2 no se utilizan en la determinacion de la frecuencia PWM
    T2CONbits.T2OUTPS3 = 0;
    T2CONbits.T2OUTPS2 = 0;
    T2CONbits.T2OUTPS1 = 0;
    T2CONbits.T2OUTPS0 = 0; 
    
    T2CONbits.TMR2ON   = 1; //habilitamos el TMR2
    
    //asignacion del prescaler 1
    T2CONbits.T2CKPS1  = 0; 
    T2CONbits.T2CKPS0  = 0;
   
    //TMR2 = 0;
    CCP1CONbits.CCP1M = 0b1100; //modo pwm
    CCP2CONbits.CCP2M = 0b1100; //modo pwm
}

//Registro10bits = PWMDutycycle/((1/Fosc)*prescalerTMR2)
//Registro10bits = 20us/((1/48000000)*1) = 960(es el 100% del dutycycle)
void PWM1_Duty(uint32_t dutycycle){
    dutycycle = (dutycycle * 960)/100;
    CCPR1L = (dutycycle & 0b1111111100)>>2; //cargo los 8 bits mas significativos al registro de 10bits
    CCP1CONbits.DC1B = (dutycycle & 0b0000000011); //cargo los 2 bits menos significativos al registro de 10bits  
}
void PWM2_Duty(uint32_t dutycycle){
    dutycycle = (dutycycle * 960)/100;
    CCPR2L = (dutycycle & 0b1111111100)>>2; //cargo los 8 bits mas significativos al registro de 10bits
    CCP2CONbits.DC2B = (dutycycle & 0b0000000011); //cargo los 2 bits menos significativos al registro de 10bits  
}
