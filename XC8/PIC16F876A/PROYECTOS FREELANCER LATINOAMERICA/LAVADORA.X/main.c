/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 6 de julio de 2024, 10:07 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "I2C.h"
#include "LCD_I2C.h"

#define AVANCE      PORTAbits.RA0
#define RETROCEDER  PORTAbits.RA1
#define START_STOP  PORTAbits.RA2

#define PRSOST_FREQ PORTAbits.RA3
#define SEG_PUERTA  PORTAbits.RA4
#define TERMOST_RES PORTAbits.RA5

#define R_IZQUIERDA     PORTBbits.RB0
#define R_EXPRIMIR      PORTBbits.RB1
#define R_DESAGUE       PORTBbits.RB2
#define L_AGUA_CALIENTE PORTBbits.RB3
#define BUZZER          PORTBbits.RB4
#define R_ENJUAGE       PORTBbits.RB5
#define NO_ASIG         PORTBbits.RB6
#define INDUCT_MOV      PORTBbits.RB7

#define R_A_CALIENTE PORTCbits.RC0
#define R_A_FRIA     PORTCbits.RC1
#define R_DETERGENTE PORTCbits.RC2
#define ENT_AVANCE   PORTCbits.RC5
#define R_DERECHA    PORTCbits.RC6
#define R_TRANCADOR  PORTCbits.RC7


char buff[20];

uint8_t estMenu=0;
uint8_t pos=0;
uint8_t agua=0;
uint8_t nivel=0;
uint8_t tiempo=0;
uint8_t flagPreLavados=0;

uint8_t itemLavado=0;


//////////////////////////////////////////////////////////////////////////////////////////////////////////////
void print_Initial_Message(void){//Mensaje inicial 
   LCD_I2C_WriteText(0,0,"PRUEBA DE PIC16F876A");      
   LCD_I2C_WriteText(1,0,"DISPLAY LCD I2C 20x4");
   LCD_I2C_WriteText(2,0," PROYECTO LAVADORA  ");
   LCD_I2C_WriteText(3,0,"1234567890ABCDEFGHIJ");
}

void message_estMenu_1(void){
    LCD_I2C_ClearText();                
    LCD_I2C_WriteText(0,0,"*LAVADOS POR DEFECTO");
    LCD_I2C_WriteText(1,0," OPCION 2");
    LCD_I2C_WriteText(2,0," OPCION 3");
    LCD_I2C_WriteText(3,0," OPCION 4");
    estMenu=1;
    pos=0;
    __delay_ms(350);
}

void message_estMenu_1_1(void){
    LCD_I2C_ClearText();                
    LCD_I2C_WriteText(0,0, "*LAVADO 1");
    LCD_I2C_WriteText(1,0, " LAVADO 2");
    LCD_I2C_WriteText(2,0, " LAVADO 3");
    LCD_I2C_WriteText(3,0, " LAVADO 4"); 
    LCD_I2C_WriteText(0,10," LAVADO 5"); 
    LCD_I2C_WriteText(1,10," CONFIG 1"); 
    LCD_I2C_WriteText(2,10," CONFIG 2"); 
    LCD_I2C_WriteText(3,10," CONFIG 3");    
    estMenu=2;
    pos=0;
    __delay_ms(350);
}

void ControlButtonRele(uint8_t cantOpciones){
    if(AVANCE==1){ 
        __delay_ms(180);
        pos++;
        if(pos>cantOpciones-1)pos=0;  
        
        for(uint8_t i=0; i<cantOpciones; i++){
            if(cantOpciones==3){
                if(pos == i) LCD_I2C_WriteText(pos+1,0,"*");
                else         LCD_I2C_WriteText(i+1,0," "); 
            }
            
            if(cantOpciones==4){
                if(pos == i) LCD_I2C_WriteText(pos,0,"*");
                else         LCD_I2C_WriteText(i,0," "); 
            }
            if(cantOpciones==8){
                if(i>=0 && i<=3){
                    if(pos == i) LCD_I2C_WriteText(pos,0,"*");
                    else         LCD_I2C_WriteText(i,0," "); 
                }else{
                    if(pos == i) LCD_I2C_WriteText(pos-4,10,"*");
                    else         LCD_I2C_WriteText(i-4,10," ");
                }  
            }
        }
    }

    if(RETROCEDER==1){
        __delay_ms(180);
        estMenu--;
        LCD_I2C_ClearText();
        switch(estMenu){
            case 0: print_Initial_Message();break;
            case 1: message_estMenu_1();    break;
            case 2: message_estMenu_1_1();  break;
        }
        if(estMenu<0) estMenu=0;
    }  
  
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

void main(void) {
    CMCON = 0X07;  //desactiva comparadores
    ADCON1 = 0X07; //todos los pines del PORTA como digitales
    
    TRISA = 0B00011111;
    TRISB = 0b00000000;
    TRISC = 0b00000000;
    
    PORTA = 0B00000000;
    PORTB = 0B00000000;
    PORTC = 0B00000000;

    LCD_I2C_Init(); 
    print_Initial_Message();
  
    while(1){
        
        switch(estMenu){
            case 0: 
                if(START_STOP) message_estMenu_1();
                
              break;
            
            case 1: 
                ControlButtonRele(4);
                if(START_STOP && pos==0) message_estMenu_1_1();
      
              break;
              
            case 2: 
                ControlButtonRele(8);
                if(START_STOP){
                    LCD_I2C_ClearText();    
                    sprintf(buff,"      LAVADO %i     ",pos+1);LCD_I2C_WriteText(0,0, buff);
                    sprintf(buff,"*AGUA  : %2i",agua);LCD_I2C_WriteText(1,0, buff);   
                    sprintf(buff," NIVEL : %2i",nivel);LCD_I2C_WriteText(2,0, buff); 
                    sprintf(buff," TIEMPO: %2i",tiempo);LCD_I2C_WriteText(3,0, buff); 
                    estMenu=3;
                    pos=0;
                    __delay_ms(350);
                }
              break;
              
            case 3: ControlButtonRele(3);
                    if(START_STOP){
                        __delay_ms(200);
                        while(pos==0 && flagPreLavados==0){
                            LCD_I2C_WriteText(1,0, " ");LCD_I2C_WriteText(1,9, "*"); 
                            if(AVANCE){
                                __delay_ms(180);
                                itemLavado++;
                                if(itemLavado>=2)itemLavado=0; 
                                
                            }
                            switch(itemLavado){
                                case 0: 
                                    LCD_I2C_WriteText(1,10, "FRIA    ");break;
                                case 1: 
                                    LCD_I2C_WriteText(1,10, "CALIENTE");break;
                            }
                            
                            if(START_STOP){
                                LCD_I2C_WriteText(1,0, "*");LCD_I2C_WriteText(1,9, " ");
                                flagPreLavados=1;
                            } 
                            
                            
                                
                        }

                    }
        }
   
    }
}
