#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C.h"
#include "TIMERS_INTERRUPT.h"
#include "R502A.h"
#include "UART.h"
#include "EEPROM.h"
#include "ADC.h"
#include <string.h>

#define IRQ        PORTAbits.RA5 

#define B_SG       PORTEbits.RE0
#define LCD_DETECT PORTEbits.RE1

#define RELE1      LATBbits.LB5
#define RELE2      LATBbits.LB4
#define RELE3      LATBbits.LB3
#define RELE4      LATBbits.LB2
#define RELE5      LATDbits.LD7
#define RELE6      LATDbits.LD6
#define RELE7      LATDbits.LD5
#define RELE8      LATDbits.LD4
#define RELE9      LATDbits.LD3
#define RELE10     LATDbits.LD2
#define RELE11     LATCbits.LC2
#define RELE12     LATDbits.LD0
#define RELE13     LATDbits.LD1

#define PIN_LCD_ON LATCbits.LC0
#define BUZZER     LATCbits.LC1 

char buffer[16];
uint16_t ADC_BTN; 


//Apagar todos los reles
void OFF_ALL_RELES(void){
    RELE1=0;RELE2=0;RELE3=0;RELE4=0;RELE5=0;RELE6=0;RELE7=0;RELE8=0;RELE9=0;RELE10=0;RELE11=0;RELE12=0;RELE13=0;    
}


void main(void) {
    TRISA = 0b00111111;  //declaro como entradas los pulsadores con resistencias pull down   
    TRISB = 0b00000000;
    TRISC = 0b00000000;
    TRISD = 0b00000000;
    TRISE = 0b00000011;
    
    INTCONbits.GIE  = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    
    OFF_ALL_RELES();   
    BUZZER=0;
    //RESET POR HARDWARE PARA EL DISPLAY LCD I2C 16X2, con esto garantizo el funcionamiento correcto al presionar el boton RESET
    PIN_LCD_ON=1;
    __delay_ms(250);
    PIN_LCD_ON=0;
    __delay_ms(250);
    
    ADC_Init(TAD_8,FOSC_4,0x1E);//Inicio el ADC con el pin AN3=VREF=3.3V para tener valores correctos de ADC al momento de calibrar los pulsadores  
    LCD_I2C_Init();
    
    while(1){  
        
        ADC_BTN = ADC_Read(0);
        sprintf(buffer,"ADC: %4i    ",ADC_BTN);
        LCD_I2C_WriteText(0,0,buffer);      
        __delay_ms(500);
  
    }//end while(1)             
}//end void main