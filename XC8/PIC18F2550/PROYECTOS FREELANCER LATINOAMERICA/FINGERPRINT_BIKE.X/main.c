#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc 
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C.h"
#include "TIMERS_INTERRUPT.h"
#include "FINGERPRINT.h"
#include "UART.h"
#include "PWM.h"

#define B1_OPEN  PORTAbits.RA0 
#define B1_CLOSE PORTAbits.RA1 
#define B2_OPEN  PORTAbits.RA2
#define B2_CLOSE PORTAbits.RA3

#define S1_OPEN  PORTAbits.RA4
#define S1_CLOSE PORTAbits.RA5

#define S2_OPEN  PORTCbits.RC4
#define S2_CLOSE PORTCbits.RC5

#define YELLOW LATBbits.LB2
#define GREEN  LATBbits.LB3
#define RED    LATBbits.LB4

#define IN1 LATCbits.LC0
#define IN2 LATBbits.LB5
#define IN3 LATBbits.LB6
#define IN4 LATBbits.LB7

char buffer[20];
uint16_t pageID;
uint8_t contID=0;

void MOTOR1_OFF(void);
void MOTOR2_OFF(void);
void SERCURING_BIKE1(void);
void SERCURING_BIKE2(void);
void REMOVE_BIKE1(void);
void REMOVE_BIKE2(void);
void REGISTER(void);
void VERIFY1_USER(void);
void VERIFY2_USER(void);
void Capturar_Huella(void);
void Eliminar_Todas_Huellas(void);

void main(void) {
    ADCON1 = 0x0F;       //todos los pines del PORTA,PORTB como digitales
    TRISA = 0b11111111;  //declaro todo el puerto A como entradas con pulsadores con resistencias 10k pull down  
    
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
    
    //Configuro los LEDS como salidas
    TRISBbits.RB2 = 0; 
    TRISBbits.RB3 = 0;
    TRISBbits.RB4 = 0;
    //Configuro los pines del PUENTE H como salidas
    TRISCbits.RC0 = 0;
    TRISBbits.RB5 = 0;
    TRISBbits.RB6 = 0;
    TRISBbits.RB7 = 0;
    //Inicio todos los LEDS apagados
    RED    = 0; 
    GREEN  = 0; 
    YELLOW = 0;
    //Inicia con motores apagados
    MOTOR1_OFF();
    MOTOR2_OFF();
    
    INTCONbits.GIE  = 1; //Habilito las interrupciones gloabales
    INTCONbits.PEIE = 1; //Habilito  interrupciones internas o de perifericos (ADC,USB,UART,ETC)
    
    PWM_Init();   //Inicializo el PWM
    PWM1_Duty(70);//Motor1 al 70% de velocidad
    PWM2_Duty(100);//Motor2 al 90% de velocidad
    LCD_I2C_Init();//Inicializo el display LCD
    Fingerprint_Init(57600);//Inicializo la comunicacion UART con el fingerprint a 57600baudios o bits/segundo     
    
    //Mensaje inicial
    LCD_I2C_WriteText(0,0,"   PIC18F2550   ");
    LCD_I2C_WriteText(1,0,"FINGERPRINT DY50"); 
    //LCD_I2C_WriteText(2,0,"FINGERPRINT DY501234"); 
    //LCD_I2C_WriteText(3,0,"FINGERPRINT DY50ABCD"); 
    __delay_ms(1000); 
    LCD_I2C_ClearText(); 
    
    ReadSysParameters();//Lee los parametros del fingerprint
    //showLCD_ReadSysPara();__delay_ms(1000); LCD_I2C_ClearText();//Muestras los parametros en el LCD por 1seg
    //Eliminar_Todas_Huellas();
          
    while(1){   
    
        //////////////////////// MOTOR1 BOTON1 SENSOR1 /////////////////////////
        //Si S1_OPEN = ON y S1_CLOSE = OFF
        if(S1_OPEN == 0 && S1_CLOSE == 1){
            LCD_I2C_WriteText(0,0," PUERTA1 ABIERTA");
            LCD_I2C_WriteText(1,0," PUERTA2        ");
        }
        
        //Si S1_OPEN = OFF y S1_CLOSE = ON
        if(S1_OPEN == 1 && S1_CLOSE == 0){
            LCD_I2C_WriteText(0,0," PUERTA1 CERRADA");
            LCD_I2C_WriteText(1,0," PUERTA2        ");
        }
        
        //Si S1_OPEN = OFF y S1_CLOSE = OFF
        if(S1_OPEN == 1 && S1_CLOSE == 1){
            LCD_I2C_WriteText(0,0," PUERTA1        ");
            LCD_I2C_WriteText(1,0," PUERTA2        ");
        }
        
               
        //Si B1_OPEN = PRESIONA y S1_OPEN = OFF y S1_CLOSE = ON
        if(B1_OPEN == 1  && S1_OPEN == 1 && S1_CLOSE == 0){          
            VERIFY1_USER();  
        }   
        
        //Si B1_CLOSE = PRESIONA y S1_OPEN = ON y S1_CLOSE = OFF
        if(B1_CLOSE == 1 && S1_OPEN == 0 && S1_CLOSE == 1){  
            REGISTER(); 
            if(S1_OPEN == 0){//Si la puerta aun sigue abierta
                while(S1_CLOSE == 1){//Mientras no se activa el S1_CLOSE, se mantiene activado el motor1               
                    LCD_I2C_WriteText(0,0,"CERRANDO PUERTA1");
                    LCD_I2C_WriteText(1,0,"................");
                    SERCURING_BIKE1();
                }           
                MOTOR1_OFF();             
            }
            LCD_I2C_ClearText();
        }
        
        /*
        //////////////////////// MOTOR2 BOTON2 SENSOR2 /////////////////////////
        //Si S2_OPEN = ON y S2_CLOSE = OFF
        if(S2_OPEN == 0 && S2_CLOSE == 1){
            LCD_I2C_WriteText(0,0," PUERTA1        ");
            LCD_I2C_WriteText(1,0," PUERTA2 CERRADA");
        }
        
        //Si S2_OPEN = OFF y S2_CLOSE = ON
        if(S2_OPEN == 1 && S2_CLOSE == 0){
            LCD_I2C_WriteText(0,0," PUERTA1        ");
            LCD_I2C_WriteText(1,0," PUERTA2 CERRADA");
        }
        
        //Si S1_OPEN = OFF y S1_CLOSE = OFF
        if(S2_OPEN == 1 && S2_CLOSE == 1){
            LCD_I2C_WriteText(0,0," PUERTA1        ");
            LCD_I2C_WriteText(1,0," PUERTA2        ");
        }
           
        //Si B2_OPEN = PRESIONA y S2_OPEN = OFF y S2_CLOSE = ON
        if(B2_OPEN == 1  && S2_OPEN == 1 && S2_CLOSE == 0){          
            VERIFY2_USER();  
        }   
            
        //Si B2_CLOSE = PRESIONA y S2_OPEN = ON y S2_CLOSE = OFF
        if(B2_CLOSE == 1 && S2_OPEN == 0 && S2_CLOSE == 1){  
            REGISTER(); 
            if(S2_OPEN == 0){//Si la puerta2 aun sigue abierta
                while(S2_CLOSE == 1){//Mientras no se activa el S2_CLOSE, se mantiene activado el motor2               
                    LCD_I2C_WriteText(0,0,"CERRANDO PUERTA2");
                    LCD_I2C_WriteText(1,0,"................");
                    SERCURING_BIKE2();
                }           
                MOTOR2_OFF();             
            }
            LCD_I2C_ClearText();
        } 
        */       
           
    }//end while(1)     
}//end void main

/*******************************************************************************************************************
                                                FUNCIONES
*******************************************************************************************************************/
void REGISTER(){
    F_TemplateNum();
    if(respFingerprint[9] == 0x00){          
        LCD_I2C_ClearText();
        contID =  respFingerprint[11]; 
    }else{
        LCD_I2C_ClearText();                     
        LCD_I2C_WriteText(0,0,"   ERROR WHEN   ");
        LCD_I2C_WriteText(1,0,"RECEIVE PACKAGE ");
        __delay_ms(3000);              
    }

    LCD_I2C_ClearText();

    LCD_I2C_WriteText(0,0," GRABAR HUELLA  ");
    sprintf(buffer,"CON ID: %3d",contID+1);
    LCD_I2C_WriteText(1,0,buffer); 
    __delay_ms(1500);


    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0," COLOCAR HUELLA ");   
    LCD_I2C_WriteText(1,0,"................"); 

    Capturar_Huella(); YELLOW = 0;//F_GenImg();
    
    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0,"HUELLA DETECTADA");   
    LCD_I2C_WriteText(1,0,"HUELLA DETECTADA");
    __delay_ms(1000);

    F_Img2Tz_1(); 

    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0," RETIRE EL DEDO ");   
    LCD_I2C_WriteText(1,0,"                ");
    __delay_ms(2500);

    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0," COLOCAR HUELLA "); 
    LCD_I2C_WriteText(1,0,"    OTRA VEZ    ");

    Capturar_Huella(); YELLOW = 0;//F_GenImg();
 
    F_Img2Tz_2(); 
    F_RegModel();     
    F_Store(contID+1);

    if(respFingerprint[9] == 0x00){
        GREEN = 1;
        LCD_I2C_ClearText(); 
        LCD_I2C_WriteText(0,0,"HUELLA REGISTRAD");
        sprintf(buffer,"ID%3d CON EXITO!",contID+1);
        LCD_I2C_WriteText(1,0,buffer);
        __delay_ms(3000); 
        GREEN = 0;
        LCD_I2C_ClearText(); 
    }else{
        YELLOW = 1;
        LCD_I2C_ClearText(); 
        LCD_I2C_WriteText(0,0,"   ERROR WHEN   ");
        LCD_I2C_WriteText(1,0,"  WRITING FLASH "); 
        __delay_ms(3000);
        YELLOW = 1;               
    }
}

void VERIFY1_USER(){ 
   
    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0," COLOCAR HUELLA "); 
    LCD_I2C_WriteText(1,0,"................"); 

    Capturar_Huella(); YELLOW = 0;//F_GenImg();

    LCD_I2C_ClearText(); 
    LCD_I2C_WriteText(0,0,"HUELLA DETECTADA");  
    LCD_I2C_WriteText(1,0,"HUELLA DETECTADA");
    __delay_ms(1000);

    F_Img2Tz_1();      
    F_Search();

    if(respFingerprint[9] == 0x00){
        GREEN = 1;
        LCD_I2C_WriteText(0,0,"HUELLA ENCONTRAD");
        pageID = (uint16_t)(respFingerprint[10]<<8) | respFingerprint[11];//armo el numero ya que llega en 2 bytes separados
        sprintf(buffer,"ID:%3d",pageID);
        LCD_I2C_WriteText(1,0,buffer);                  
        __delay_ms(3000);
        GREEN = 0;
        /////////////////////////////////////
        if(S1_CLOSE == 0){
            while(S1_OPEN == 1){               
                    LCD_I2C_WriteText(0,0,"ABRIENDO PUERTA1");
                    LCD_I2C_WriteText(1,0,"................");
                    REMOVE_BIKE1();
            }           
            MOTOR1_OFF();    
        }
        LCD_I2C_ClearText();
    }else{         
        RED = 1;
        LCD_I2C_ClearText(); 
        LCD_I2C_WriteText(0,0,"   USUARIO NO   ");
        LCD_I2C_WriteText(1,0,"   ENCONTRADO   ");
        __delay_ms(3000); 
        RED = 0;
        LCD_I2C_ClearText();        
    }    
}

void VERIFY2_USER(){ 
   
    LCD_I2C_ClearText();
    LCD_I2C_WriteText(0,0," COLOCAR HUELLA "); 
    LCD_I2C_WriteText(1,0,"................"); 

    Capturar_Huella(); YELLOW = 0;//F_GenImg();

    LCD_I2C_ClearText(); 
    LCD_I2C_WriteText(0,0,"HUELLA DETECTADA");  
    LCD_I2C_WriteText(1,0,"HUELLA DETECTADA");
    __delay_ms(1000);

    F_Img2Tz_1();      
    F_Search();

    if(respFingerprint[9] == 0x00){
        GREEN = 1;
        LCD_I2C_WriteText(0,0,"HUELLA ENCONTRAD");
        pageID = (uint16_t)(respFingerprint[10]<<8) | respFingerprint[11];//armo el numero ya que llega en 2 bytes separados
        sprintf(buffer,"ID:%3d",pageID);
        LCD_I2C_WriteText(1,0,buffer);                  
        __delay_ms(3000);
        GREEN = 0;
        /////////////////////////////////////
        if(S1_CLOSE == 0){
            while(S1_OPEN == 1){               
                    LCD_I2C_WriteText(0,0,"ABRIENDO PUERTA2");
                    LCD_I2C_WriteText(1,0,"................");
                    REMOVE_BIKE2();
            }           
            MOTOR2_OFF();    
        }
        LCD_I2C_ClearText();
    }else{         
        RED = 1;
        LCD_I2C_ClearText(); 
        LCD_I2C_WriteText(0,0,"   USUARIO NO   ");
        LCD_I2C_WriteText(1,0,"   ENCONTRADO   ");
        __delay_ms(3000); 
        RED = 0;
        LCD_I2C_ClearText();        
    }    
}

void Capturar_Huella(){
    while(F_GenImg()>=800){//800 equivale a 5seg aprox
            YELLOW = 0;
            LCD_I2C_ClearText(); 
            __delay_ms(500);
            LCD_I2C_WriteText(0,0,"RETIRE EL DEDO Y");   
            LCD_I2C_WriteText(1,0,"VUELVA A COLOCAR");           
            YELLOW = 1;
        }    
}

void Eliminar_Todas_Huellas(){
    F_Empty();      
    showLCD_F_Empty();
    while(1); 
}

void MOTOR1_OFF(){
    IN1 = 0; 
    IN2 = 0;
}

void MOTOR2_OFF(){
    IN3 = 0; 
    IN4 = 0;
}

void SERCURING_BIKE1(){
    IN1 = 1; 
    IN2 = 0;
}

void SERCURING_BIKE2(){
    IN3 = 1; 
    IN4 = 0;
}

void REMOVE_BIKE1(){
    IN1 = 0; 
    IN2 = 1;
}
void REMOVE_BIKE2(){
    IN3 = 0; 
    IN4 = 1;
}