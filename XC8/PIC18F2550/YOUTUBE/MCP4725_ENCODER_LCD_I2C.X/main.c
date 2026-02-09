/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 02 de Marzo de 2022, 10:22 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C_16X2.h"
#include "MCP4725.h"

#define led LATCbits.LATC0
// pines a conectar del encoder rotativo
#define SW  PORTAbits.RA0  //button
#define DT  PORTAbits.RA1  //A
#define CLK PORTAbits.RA2  //B

int16_t encoder;
char bufferEncoder[16],bufferVolt[16];
uint8_t bit_anterior = 0, bit_actual = 0, bit_armado = 0;  //variables para el enconder
uint8_t mem=0,suma=0;//variables para el pulsador del encoder

float voltaje,Vref=4.7;
int16_t cont=0,pasos=1;


void TMR0_Init(){ //tiempo para cada 5ms aprox para la lectura del encoder
    //Use el "Timer Calculator" de mikroC for Pic para facilitarme estos datos 
    T0CON  = 0x88; //configuro el registro sin preescaler
    //55536
    TMR0H  = 0xD8;
    TMR0L  = 0xF0;
    
    INTCONbits.GIE    = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE   = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    INTCONbits.TMR0IE = 1; //habilito la interrupcion por TMR0  
}

void __interrupt() interrupcion(){//cada 5ms

    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0H = 0xD8;        //recargo el mismo valor: 55536
        TMR0L = 0xF0;
        //aqui entra el codigo 
        //FUNCION PARA LEER EL ENCODER ROTATIVOS, me base de aqui: https://www.youtube.com/watch?v=6c5nL2tcCs0&t=607s           
        bit_actual = (uint8_t)((DT << 1) | CLK);                  //convierto a 'uint8_t' el valor ya que al compilar me daba un warning "la conversión implícita pierde precisión entera: 'int' a 'uint8_t'"
        bit_armado = (uint8_t)((bit_anterior << 2) | bit_actual); 
        bit_anterior = bit_actual;
        
        //Lectura de encoder rotativo de 20 posiciones
        if(bit_armado==14) encoder+=pasos;//si giro el encoder en sentido horario aumento        
        if(bit_armado==4)  encoder-=pasos;//si giro el encoder en sentido antihorario disminuyo         
        
        //Lectura de encoder rotativo de 30 posiciones
        //if( (bit_armado==14)||(bit_armado==7) )encoder+=10;//si giro el encoder en sentido horario aumento  
        //if( (bit_armado==4) ||(bit_armado==2) )encoder-=10;//si giro el encoder en sentido antihorario disminuyo      
        
        if(encoder<=0)encoder=0;      //minimo 0
        if(encoder>=4095)encoder=4095;//maximo 4095       
    }
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OSCCON = 0x72;    //oscilador interno a 8MHz
    TRISA=0b00000111; //los pines del encoder como entradas digitales   
    TRISC=0;
    LATC=0;
    TMR0_Init();      //inicio las configuraciones de los registros del TMR0
     
    LCD_I2C_Init(); 
    encoder = MCP4725_Read();   //almaceno el dato leido de la EEPROM del MCP4725 y lo guardo en la variable encoder
    LCD_I2C_WriteText(0,0,"PIC18F2550/4550 ");
    LCD_I2C_WriteText(1,0,"MCP4725  ENCODER");
    __delay_ms(1500);
    LCD_I2C_ClearText();
    
    
      
    while(1){          
        sprintf(bufferEncoder,"ENC: %4.0f",(float)encoder);
        LCD_I2C_WriteText(0,0,bufferEncoder);
        
        MCP4725_Out_EEPROM(encoder); //genero el voltaje de salida y ala vez guardo en la EEPROM del MCP4725
        voltaje = encoder*Vref/4095;
        sprintf(bufferVolt,"OUT: %1.2fV",voltaje);
        LCD_I2C_WriteText(1,0,bufferVolt);
             
        if(SW==0){
            __delay_ms(180);
            cont++;
            if(cont==3)cont=0;
        }
        
        switch(cont){
            case 0: pasos=1;   LCD_I2C_WriteText(0,11,"P:  1");break;
            case 1: pasos=10;  LCD_I2C_WriteText(0,11,"P: 10");break;
            case 2: pasos=100; LCD_I2C_WriteText(0,11,"P:100");break;
        }
    }     
}
