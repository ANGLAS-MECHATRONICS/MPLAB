#include <xc.h>
#include "config.h"

void main(void) {
    
    
    /*
     * FORMULA PARA EL PERIODO DEL PWM EXTRAIDA DEL DATASHEET: 
     * PeriodoPWM = (PR2+1)*4*(1/Fosc)*prescalerTMR2
     * Despejando: 
     *              PR2 = (PeriodoPWM/(4*(1/Fosc)*prescalerTMR2))-1
     * 
     * FORMULA PARA EL DUTY CyCLE PWM EXTRAIDA DEL DATASHEET: 
     * PWMDutycycle = (Registro10bits)*4*(1/Fosc)*prescalerTMR2
     * Despejando: 
     *              Registro10bits = PWMDutycycle/((1/Fosc)*prescalerTMR2)
     * 
     * 
     * PeriodoPWM=42us=PWMDutycycle100% y dutyCicle=100%
     * 
     * PR2 = 42us/(4*(1/10Mhz)*1)
     * PR2 = 105
     * 
     * Registro10bits = 42us/((1/10Mhz)*1)
     * Registro10bits = 420
     */
    
    TRISCbits.RC2 = 0; //configuro pin PWM1 como salida
    PR2 = 105;         //cargo el registro PR2 con el valor calculado
    //cargo el registro CCPR1L  con el valor calculado
    CCPR1L = (420 & 0b1111111100)>>2; //cargo los 8 bits mas significativos al registro de 10bits
    CCP1CONbits.DC1B = (420 & 0b0000000011); //cargo los 2 bits menos significativos al registro de 10bits
    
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
    ///////////////////////////////////////////
    TMR2 = 0;
    CCP1CONbits.CCP1M = 0b1100; //modo pwm

    while(1){     
    }
}
