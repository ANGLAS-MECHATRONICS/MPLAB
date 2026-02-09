#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "TIMERS_INTERRUPT.h"
#include "LCD_I2C_16X2.h"
#include "HC-SR04.h"
#include "KEYPAD_4X4.h"
#include "ADC.h"

#define led LATBbits.LATB4


uint8_t key;
char buff[16];
uint16_t T1,T2,PH,GAS,distancia;
uint8_t memT1=0,memT2=0,memHC=0,memPH=0,memGAS=0;

unsigned long millis_count=0;
unsigned long t1=0;

void TMR1_Init(){
  T1CON	 = 0x01;
  TMR1IF = 0;
  TMR1H	 = 0xF8;
  TMR1L	 = 0x30;
  TMR1IE = 1;
  INTCON = 0xC0;
}

void __interrupt() interrupcion(){   
    if (TMR1IF==1){  
        TMR1IF = 0;
        TMR1H	 = 0xF8;
        TMR1L	 = 0x30;
        //Enter your code here
        millis_count++;     
    }
}

unsigned long millis(){
    return(millis_count); //retorna el valor del contador
}

void Seleccion_Sensores(void){
    key = Keypad4x4();
    switch(key){
        case '1':memT1=1;memT2=0;memPH=0;memGAS=0;memHC=0;break;
        case '2':memT1=0;memT2=1;memPH=0;memGAS=0;memHC=0;break;
        case '3':memT1=0;memT2=0;memPH=1;memGAS=0;memHC=0;break;
        case '4':memT1=0;memT2=0;memPH=0;memGAS=1;memHC=0;break;
        case '5':memT1=0;memT2=0;memPH=0;memGAS=0;memHC=1;break;
    }
}

float read_PH(void){
  float calibration_value = 21.34;
  int buffer_arr[10], temp;
  int avgval = 0;
  
  for (int i = 0; i < 10; i++){
    buffer_arr[i] = ADC_Read(2);
  }
  
  for (int i = 0; i < 9; i++){
    for (int j = i + 1; j < 10; j++){
      if (buffer_arr[i] > buffer_arr[j]){
        temp = buffer_arr[i];
        buffer_arr[i] = buffer_arr[j];
        buffer_arr[j] = temp;
      }
    }
  }
  
  for (int i = 2; i < 8; i++)
    avgval += buffer_arr[i];
    
  float volt = (float)avgval * 5.0 / 1024 / 6;
  float ph_act = -5.70 * volt + calibration_value;

  return ph_act;
}

double map(float valor, float entradaMin, float entradaMax, float salidaMin, float salidaMax){                                
    return ((((valor-entradaMin)*(salidaMax-salidaMin))/(entradaMax-entradaMin))+salidaMin); 
} 

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISBbits.RB4=0;  
    led=0;
  
    HC_SR04_Init();
    TMR0_Init();
    TMR1_Init();
    Keypad4x4_Init();
    ADC_Init(TAD_8,FOSC_4,AN0_TO_AN3_ANALOG);
    LCD_I2C_Init(); 
    
    LCD_I2C_WriteText(0,0,"   PIC18F2550   ");      
    LCD_I2C_WriteText(1,0,"   BIODIGESTOR  ");
    __delay_ms(2000);
    LCD_I2C_ClearText();
    memT1=1;
      
    while(1){ 
        key = Keypad4x4();
        LCD_I2C_ClearText();
   
        if(key=='1'){memT1 =1;}
        if(key=='2'){memT2 =1;}
        if(key=='3'){memPH =1;}
        if(key=='4'){memGAS=1;}
        if(key=='5'){memHC =1;}
        ////////// TEMPERATURA 1  /////////////////
        while(memT1 == 1){        
            Seleccion_Sensores();
            T1 = ((ADC_Read(0)*1.304) - 685.75);   
            LCD_I2C_WriteText(0,0," TEMPERATURA 1  ");
            sprintf(buff,"      %2iC",T1);
            
            if(millis()-t1>=1000){          
                LCD_I2C_WriteText(1,0,buff); 
                t1 = millis();
            }       
        }
        ////////// TEMPERATURA 2  /////////////////
        while(memT2 == 1){  
            Seleccion_Sensores();
            T2 = ((ADC_Read(1)*1.304) - 685.75); 
            LCD_I2C_WriteText(0,0," TEMPERATURA 2  ");
            sprintf(buff,"      %2iC",T2);
            
            if(millis()-t1>=1000){             
                LCD_I2C_WriteText(1,0,buff);
                t1 = millis();
            }               
        }
        /////////////////// PH ////////////////////
        while(memPH == 1){//PH 
            Seleccion_Sensores();
            LCD_I2C_WriteText(0,0,"       PH       ");
            sprintf(buff,"      %2.2f",read_PH());
            
            if(millis()-t1>=1000){   
                LCD_I2C_WriteText(1,0,buff); 
                t1 = millis();           
            }           
        }
        ////////////////// GAS ////////////////////
        while(memGAS == 1){//GAS
            Seleccion_Sensores();
            GAS = map(ADC_Read(3),0,1023,10,1000); 
            LCD_I2C_WriteText(0,0,"      GAS       ");
            sprintf(buff,"     %4ippm",GAS);
    
            if(millis()-t1>=1000){   
                LCD_I2C_WriteText(1,0,buff); 
                t1 = millis();      
            }
        }  
        /////////////// DISTANCIA /////////////////
        while(memHC == 1){//Distancia
            Seleccion_Sensores();
            distancia = ObtenerDistancia();
            LCD_I2C_WriteText(0,0,"   DISTANCIA    ");
            sprintf(buff,"      %2dcm   ",distancia);
            
            if(millis()-t1>=1000){   
                LCD_I2C_WriteText(1,0,buff);
                t1 = millis();      
            }
        }      
    }//end while(1)     
}//end void main())
