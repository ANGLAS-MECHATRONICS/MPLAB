#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "ADC.h"

#define OUT PORTAbits.RA1
#define EN   LATAbits.LA2
#define STEP LATAbits.LA3
#define DIR  LATAbits.LA4

double lm35; 
uint16_t rpm; 
uint16_t cont=0;
char buf_T[16];
const uint16_t tiempo = 1500; // 800us RAPIDO Y 3000us LENTO (onda cuadrada)

void motorOn(){
    EN = 0;
}
void motorOf(){
    EN = 1;
}

void GirarHorario(uint8_t numVueltas){
    motorOn();
    DIR = 1;
    for(uint16_t i=0; i<numVueltas*200; i++){
        STEP = 1;
        __delay_us(tiempo);
        STEP = 0;
        __delay_us(tiempo);
    }  
    motorOf();
}

void GirarAntihorario(uint8_t numVueltas){
    motorOn();
    DIR = 0;
    for(uint16_t i=0; i<numVueltas*200; i++){
        STEP = 1;
        __delay_us(tiempo);
        STEP = 0;
        __delay_us(tiempo);
    }  
    motorOf();
}

void main(void) {
    
    OSCCON = 0x72;    //oscilador interno a 8MHz
    
    ADC_Init(TAD_8,FOSC_4);
    
    TRISAbits.RA0 = 1; //entrada analogica
    TRISAbits.RA1 = 1; //entrada digital
    
    TRISAbits.RA2 = 0; //salida digital
    TRISAbits.RA3 = 0; //salida digital
    TRISAbits.RA4 = 0; //salida digital
    
    LATA = 0; //Inicio apagado
    motorOf();
   
    LCD_I2C_Init(); 

      
    while(1){  
        rpm = 150000/tiempo; 
        sprintf(buf_T,"RPM: %3i",rpm);
        LCD_I2C_WriteText(0,0,buf_T);
        
        sprintf(buf_T,"CANT LATAS: %3i",cont);
        LCD_I2C_WriteText(1,0,buf_T);      
        
        lm35 = (ADC_Read(0)*5000.0/1023)/10;          
        sprintf(buf_T,"T: %2.0f",lm35);
        LCD_I2C_WriteText(0,9,buf_T);
        
        sprintf(buf_T,"%c",223);
        LCD_I2C_WriteText(0,14,buf_T);
        LCD_I2C_WriteText(0,15,"C");

        if(OUT == 0){
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0," LATA DETECTADA "); 
            LCD_I2C_WriteText(1,0,"................");
            __delay_ms(1500);  
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0,"APLASTANDO LATA "); 
            LCD_I2C_WriteText(1,0,"................");
            
            GirarHorario(5);  
            
            cont++;
            LCD_I2C_ClearText();      
        }else{
            motorOf();
        }   
    }     
}
