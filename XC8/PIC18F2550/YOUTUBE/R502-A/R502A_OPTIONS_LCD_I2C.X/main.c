/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Creado el 21 de Junio de 2022, 11:44 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C.h"
#include "TIMERS_INTERRUPT.h"
#include "R502A.h"
#include "UART.h"

#define B1   PORTAbits.RA0 
#define B2   PORTAbits.RA1
#define B3   PORTAbits.RA2
#define B4   PORTAbits.RA3
#define B_OK PORTAbits.RA4

uint8_t contID=1;
char buffer[16];
uint32_t contOK=0,contDelete=0;
uint8_t mem=0;
uint8_t suma=0;

void ControlButtonID(void){//funcion para aumentar o reducir el contID
    if(B2){ 
        __delay_ms(180);
        contID++;
        LCD_I2C_ClearText();
        if(contID>FingerLibrarySize-1)contID=FingerLibrarySize-1;           
    }

    if(B1){
        __delay_ms(180);
        contID--;
        LCD_I2C_ClearText();
        if(contID<1)contID=1;      
    }    
}

void main(void) {
    ADCON1 = 0x0F;       //todos los pines del PORTA,PORTB como digitales
    TRISA = 0b00011111;  //declaro como entradas los pulsadores con resistencias pull down   
    INTCONbits.GIE  = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,USART,ETC)
    
    LCD_I2C_Init();  
    Fingerprint_Init(57600);    
     
    LCD_I2C_WriteText(0,0,"   PIC18F2550   ");
    LCD_I2C_WriteText(1,0,"FNGRPRINT R502-A"); 
    __delay_ms(1000); 
    LCD_I2C_ClearText();
    
    VfyPwd();showLCD_VfyPwd();
    //ChangePasswordTo(1234);
    //ChangeBaudrateTo(115200);
    ReadSysParameters();showLCD_ReadSysPara();
    while(!B_OK);    
    LCD_I2C_ClearText();
         
    while(1){   
        LCD_I2C_WriteText(0,0,"1.Match 2.Enroll");
        LCD_I2C_WriteText(1,0,"3.Delet 4.Users ");
        
        /////////////////// 1.MATCH FINGER //////////////////////////
        if(B1){
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0,"  PLACE FINGER  ");   
            LCD_I2C_WriteText(1,0,"................"); 
 
            F_GenImg();
            
            LCD_I2C_ClearText(); 
            LCD_I2C_WriteText(0,0,"  PLACE FINGER  ");   
            LCD_I2C_WriteText(1,0,"Finger detected ");
            __delay_ms(1000);

            F_Img2Tz_1();      
            F_Search();
            
            showLCD_F_Search();
        }//end if(B1)       
        
        /////////////////// 2.ENROLL FINGER //////////////////////////
        if(B2){  
            __delay_ms(200);
            LCD_I2C_ClearText();
       
            while(!B_OK){                      
                LCD_I2C_WriteText(0,0," ENROLL FINGER  ");
                sprintf(buffer,"ENTER ID: %3d",contID);
                LCD_I2C_WriteText(1,0,buffer); 
                ControlButtonID();
            }
            
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0,"  PLACE FINGER  ");   
            LCD_I2C_WriteText(1,0,"................"); 
            
            F_GenImg();

            LCD_I2C_ClearText(); 
            LCD_I2C_WriteText(0,0,"  PLACE FINGER  ");   
            LCD_I2C_WriteText(1,0,"Finger detected ");
            __delay_ms(1000);

            F_Img2Tz_1(); 
                      
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0," REMOVE FINGER  ");   
            LCD_I2C_WriteText(1,0,"                ");
            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
            __delay_ms(1500);
            
            LCD_I2C_ClearText();
            LCD_I2C_WriteText(0,0,"  PLACE FINGER  ");   
            LCD_I2C_WriteText(1,0,"     Again      ");

            F_GenImg();
            F_Img2Tz_2(); 
            F_RegModel();     
            F_Store(contID);
            
            showLCD_F_Store(contID);     
        }//end if(B2)

        /////////////////// 3.DELETE FINGER //////////////////////////
        if(B3){
            __delay_ms(200);
            LCD_I2C_ClearText();
       
            while(!B_OK){                    
                LCD_I2C_WriteText(0,0," DELETE FINGER  ");
                sprintf(buffer,"ENTER ID: %3d",contID);
                LCD_I2C_WriteText(1,0,buffer);                  
                ControlButtonID();
            }
                
            F_DeletChar(contID);
            showLCD_F_DeletChar(contID);    
        }            
        /////////////////// 4.USERS //////////////////////////
        if(B4){
            F_TemplateNum();
            showLCD_F_TemplateNum();      
        }   
        /////////////////// 5.DELETE ALL //////////////////////////
        while(B_OK){     
            contOK=0;
            while(B_OK){           
                if(contOK>1000000){//aprox 3seg
                    LCD_I2C_ClearText();
                    suma=3;//para que inicie en NO
                    while(contOK!=0){      
                        LCD_I2C_WriteText(0,0,"DELET ALL USERS?");
                        LCD_I2C_WriteText(1,1,"YES");
                        LCD_I2C_WriteText(1,6,"NO");
                        //////////// TOGGLE /////////////////////////////////  
                        if(B_OK == 1 && mem == 0){mem = 1;}
                        if(B_OK == 0 && mem == 1){suma++;mem = 0;}
                        if(suma==1){suma=2;LCD_I2C_WriteText(1,0,"*YES  NO");}
                        if(suma==3){suma=0;LCD_I2C_WriteText(1,0," YES *NO");}
                        
                        ///////////////// NO /////////////////////////////////
                        while(B_OK && suma==0){
                            contDelete=0;
                            while(B_OK && suma==0){
                                if(contDelete>1000000){//aprox 3seg
                                    LCD_I2C_ClearText();
                                    LCD_I2C_WriteText(0,0,"USERS NO DELETED");
                                    LCD_I2C_WriteText(1,0,"                ");
                                    __delay_ms(2000);
                                    suma=3;
                                    contOK=0;   
                                }else{
                                    contDelete++;
                                }   
                            }//end while(B_OK && suma==0)          
                        }//while(B_OK && suma==0)

                        ///////////////// YES /////////////////////////////////
                        while(B_OK && suma==2){
                            contDelete=0;
                            while(B_OK && suma==2){
                                if(contDelete>1000000){//aprox 3seg 
                                    F_Empty();      
                                    showLCD_F_Empty();
                                    suma=1;
                                    contOK=0;   
                                }else{
                                    contDelete++;
                                }   
                            }//end while(B_OK && suma==0)          
                        }//while(B_OK && suma==0)                                                       
                    }//end while(contOK!=0)
                }else{
                    contOK++;
                }
            }//end while(B_OK)
        }//end while(B_OK)
    }//end while(1)     
}//end void main


