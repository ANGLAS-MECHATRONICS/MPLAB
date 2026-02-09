#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "ADC.h"
#include "FUNCION_MAP.h"

#define B1  PORTAbits.RA4
#define B2  PORTAbits.RA5
#define ENB LATCbits.LATC0

const double pulsos=36;//cantidad de agujeros del disco
const double radio = 0.022;//radio del disco en metros

double velMS,velInicial=0,velFinal=0,aceleracion=0,tiempo=0;
uint8_t flagTiempo=0,flagT=0;
uint32_t RPM=0;
int32_t tiempoInicial=0,tiempoFinal=0;
uint16_t dutycycle;
char buff[16];
uint8_t mem=0,suma=0;
volatile uint32_t contEncoder=0;
uint32_t millis_count=0;
uint32_t t1=0;

void TMR0_Init(){ //tiempo para cada 1ms
    T0CON = 0xC2; //configuro el registro sin preescaler
    TMR0L = 0x06; //recargo el mismo valor
    GIE = 1;      //Habilito las interrupciones gloabales 
    TMR0IE = 1;   //habilito la interrupcion por TMR0
}

uint32_t millis(){
    return(millis_count); //retorna el valor del contador
}

void INT2_Init(){//interrupcion externa por INT2 para leer el encoder
    TRISBbits.RB2 = 1; //entrada digital 
    INTCON3bits.INT2IE = 1; //habilito la interrupcion externa INT2 
    INTCON3bits.INT2IF = 0; //bandera cero, sin detectar interrupcion
    INTCON2bits.INTEDG2 = 0; //flaco de subida de 0 a 1
    INTCONbits.GIE = 1; //habilito las interrupcion gloabales
}

void PWM1_Init(){
    TRISCbits.RC2 = 0; //configuro pin PWM1 como salida
    TRISCbits.RC1 = 0; //configuro pin PWM2 como salida   
    //PR2 = (PeriodoPWM/(4*(1/Fosc)*prescalerTMR2))-1
    // PeriodoPWM = 20us, PeriodoPWM = 1/Fpwm=  = 1/50kHz, Fosc=8000000, prescalerTMR2=1
    //PR2 = (20us/(4*(1/8000000)*1))-1
    PR2 = 39;//cargo el registro PR2 con el valor calculado PR2=39 para generar una Frecuencia del PWM de 50kHz  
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
//Registro10bits = 20us/((1/8000000)*1) = 160(es el 100% del dutycycle)
void PWM1_Duty(uint16_t dutycycle){
    CCPR1L = (dutycycle & 0b1111111100)>>2; //cargo los 8 bits mas significativos al registro de 10bits
    CCP1CONbits.DC1B = (dutycycle & 0b0000000011); //cargo los 2 bits menos significativos al registro de 10bits  
}
void PWM2_Duty(uint16_t dutycycle){
    CCPR2L = (dutycycle & 0b1111111100)>>2; //cargo los 8 bits mas significativos al registro de 10bits
    CCP2CONbits.DC2B = (dutycycle & 0b0000000011); //cargo los 2 bits menos significativos al registro de 10bits  
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz

    TRISAbits.RA0 = 1; //entrada analogica
    TRISAbits.RA4 = 1; //entrada digital
    TRISAbits.RA5 = 1; //entrada digital
    
    TRISCbits.RC0 = 0; //salida digital
        
    LATA=0;//inicio apagado todo
    ENB=0;//incio el motor apagado
    
    INT2_Init();
    TMR0_Init();
    PWM1_Init();  
    PWM1_Duty(0);
    PWM2_Duty(0);
    ADC_Init(TAD_8,FOSC_4);
    LCD_I2C_Init();
    LCD_I2C_ClearText();
    LCD_I2C_WriteText(1,0,"Vi0.0 Vf0.0 ");
    ENB=1;
      
    while(1){          

        dutycycle = (uint16_t)map(ADC_Read(0),0,1023,0,160);  
       
        //Muestro en la LCD cada 1000ms 
        if(millis()-t1>=1000){ 
            RPM = (contEncoder*60)/pulsos;
            velMS = 2*3.1416*radio*RPM/60;//https://vodoprovod.blogspot.com/2021/04/convertir-rpm-en-ms.html
            sprintf(buff,"%4luRPM",RPM);   LCD_I2C_WriteText(0,0,buff);
            sprintf(buff,"%2.1fm/s",velMS);LCD_I2C_WriteText(0,8,buff);
            contEncoder=0;
            t1=millis(); 
        }  
        
        if(B2){
            flagTiempo=1;
            if(flagTiempo==1 && flagT==0){
                tiempoInicial = millis();    
                velInicial = velMS;
                flagT=1; 
                flagTiempo=0;
                sprintf(buff,"Vi%2.1f",velMS);// en m/s
                //sprintf(buff,"I:%4lu",velInicial);
                LCD_I2C_WriteText(1,0,buff);
            }else if(flagT==1){
               tiempoFinal=millis();
               velFinal = velMS;
               sprintf(buff,"Vf%2.1f",velMS);//en m/s
               //sprintf(buff,"F:%4lu",velFinal);
               LCD_I2C_WriteText(1,6,buff);
            }
        }else{
            flagT=0;
            tiempo = tiempoFinal - tiempoInicial;
            if(tiempo != 0){
                aceleracion = (velFinal - velInicial)/(tiempo/1000);
            }
            if(aceleracion>=0){ 
                sprintf(buff,"a%2.1f",aceleracion);
                LCD_I2C_WriteText(1,12,buff);
            }else{
                aceleracion = aceleracion*-1;
                sprintf(buff,"a%2.1f",aceleracion);
                LCD_I2C_WriteText(1,12,buff);
            }    
        }
        
        if(B1 == 1 && mem == 0){mem = 1;}
        if(B1 == 0 && mem == 1){suma++;mem = 0;}
        if(suma%2){
            LCD_I2C_WriteText(0,15,"H");
            PWM1_Duty(dutycycle);PWM2_Duty(0);
        }else{
            LCD_I2C_WriteText(0,15,"A");
            PWM1_Duty(0);PWM2_Duty(dutycycle);
        }
    }     
}

void __interrupt() interrupcion(){
 if(INT2IF==1){
     INT2IF=0;
     contEncoder++;
 }
 if(TMR0IF==1){//cada 1ms  
    TMR0IF=0;     //clareo la bandera del TMR0
    TMR0L = 0x06; //recargo el mismo valor
    millis_count++;
 }
}