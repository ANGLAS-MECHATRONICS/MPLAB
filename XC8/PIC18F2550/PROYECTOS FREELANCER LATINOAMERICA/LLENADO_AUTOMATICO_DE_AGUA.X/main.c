#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"

#define BUTTON_PIN  PORTAbits.RA0
#define RELAY1      LATAbits.LA1
#define RELAY2      LATAbits.LA2
#define RELAY3      LATAbits.LA3
#define SENSOR_IR   PORTAbits.RA4
#define SENSOR_CONT PORTAbits.RA5

int cont=0,cant=0;
int tiempo;
char buffer[16];
int flag1=0,flag2=0,flag3=0,inicio=0;

void TMR0_Init(){ //tiempo 1ms    
    T0CON  = 0xC2; //configuro el registro TMR0    
    TMR0L  = 0x06; //cargo el valor para generar 1ms
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 5ms

    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0        
        TMR0L = 0x06;//recargo el mismo valor
        //aqui entra el codigo
        if(flag1==1){
          cont++;
            if(cont==1000){
                cont=0;
                tiempo++;
            }  
        }
        
        if(flag2==1){
          cont++;
            if(cont==1000){
                cont=0;
                tiempo++;
            }  
        }        
        
    }
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz

    TRISAbits.RA0 = 1;//entrada para el pulsador
    TRISAbits.RA1 = 0;//salida relay1
    TRISAbits.RA2 = 0;//salida relay2
    TRISAbits.RA3 = 0;//salida relay3 
    TRISAbits.RA4 = 1;//entrada para el sensor IR
    TRISAbits.RA5 = 1;//entrada para el sensor contador
    
    LATA=0;//inicia todo el puerto A apagado
    
    TMR0_Init();//inicio las configuraciones de los registros del TMR0
    
    LCD_I2C_Init(); 
    LCD_I2C_WriteText(0,0,"BIENVENIDO :D ");      
    LCD_I2C_WriteText(1,0,"PROY. GRUPO 8  ");
    __delay_ms(1000);  
    LCD_I2C_ClearText();
            
    LCD_I2C_WriteText(0,0,"PRESIONE START ");      
    LCD_I2C_WriteText(1,0," PARA COMENZAR ");
    
    while(BUTTON_PIN == 0);
    LCD_I2C_ClearText();
    inicio=1;
      
    while(1){  

        if(inicio == 1){        
            RELAY1 = 1; 
            RELAY2 = 0;
            RELAY3 = 0;
            LCD_I2C_WriteText(0, 0, "RELE 1 ON"); 
            
            while(SENSOR_IR==1){//mientras no detecta el sensor IR             
                sprintf(buffer,"TIEMPO: %2d",tiempo);
                LCD_I2C_WriteText(1,0,buffer);
                flag1=1;                
            }
            tiempo=0;
            inicio=0;
        }
        
        if(flag1==1){
            RELAY1 = 0; 
            RELAY2 = 1;
            RELAY3 = 1;          
            flag1 = 0;
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0, 0, "RELE 2 RELE 3 ON"); 
            tiempo=0;
            flag2=1;
        }
        
        if(flag2==1){
            sprintf(buffer,"TIEMPO: %2d",tiempo);
            LCD_I2C_WriteText(1,0,buffer);
        }
        
        if(flag2==1 && tiempo==3){
            LCD_I2C_ClearText();
            while(SENSOR_CONT==0){    
                RELAY2 = 0;
                RELAY3 = 0;
                sprintf(buffer,"CANT.BOTELLAS:%2d",cant);
                LCD_I2C_WriteText(0,0,buffer);            
            }
            cant = cant + 3;
            sprintf(buffer,"CANT.BOTELLAS:%2d",cant);
            LCD_I2C_WriteText(0,0,buffer);
            __delay_ms(2000);
            
            
            
            RELAY1 = 1; 
            RELAY2 = 0;
            RELAY3 = 0;          
            flag2 = 0;
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0, 0, "RELE 1 ON");  
            tiempo=0;
            flag1=0;
            inicio=1;
        }        
    }     
}
