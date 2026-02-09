// Iniciando el 22 de mayo de 2024, 5:22 PM
// Culminado el 30 de mayo de 2024, 7:28 PM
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

/*******************************************************************************/
// VALORES A CAMBIAR
#define VALUE_B1    180
#define VALUE_B2    343
#define VALUE_B3    512
#define VALUE_B4    696
#define VALUE_B5    891
#define VALUE_B5_B3 906
#define VALUE_B5_B4 918

//Tiempos en milisegundos
//Tiempo de reles
uint16_t tiempoRele1_12   = 1500;
uint16_t tiempoRele13     = 1500;
uint16_t tiempoTodosReles = 1500;
//Tiempo y veces de buzzer OK
uint16_t CantidadVeceSonidoBuzzer = 3;
uint16_t tiempoSonidoBuzzerOk     = 100;
//Tiempo de buzzer ERROR
uint16_t tiempoSonidoBuzzerError  = 1500;

//MENSAJE INICIAL          "1234567890123456" -> SOLO 16 CARACTERES POR FILA
char mensajeInicial_L1[16]="CONFIGURACION DE";
char mensajeInicial_L2[16]="HUELLAS DIGITAL ";
 
//*******************************************************************************/

#define RANGE     3

#define MODE_CONFIG 1
#define MODE_NORMAL 0

#define VACIO  0
#define LLENO  1
#define SELECT 2
#define BACK   3

//470K  180
#define B1_I (VALUE_B1-RANGE) 
#define B1_F (VALUE_B1+RANGE)
//200K  343
#define B2_I (VALUE_B2-RANGE)
#define B2_F (VALUE_B2+RANGE)
//100K  512
#define B3_I (VALUE_B3-RANGE) 
#define B3_F (VALUE_B3+RANGE)
//47K
#define B4_I (VALUE_B4-RANGE) 
#define B4_F (VALUE_B4+RANGE)
//15K
#define B5_I (VALUE_B5-RANGE) 
#define B5_F (VALUE_B5+RANGE)
//BUTTON 5 Y 3 ALA VEZ
#define B5_B3_I (VALUE_B5_B3-RANGE) 
#define B5_B3_F (VALUE_B5_B3+RANGE)
//BUTTON 5 Y 4 ALA VEZ
#define B5_B4_I (VALUE_B5_B4-RANGE) 
#define B5_B4_F (VALUE_B5_B4+RANGE)


const uint8_t  ch_Vacio[8]  = {0x1F,0x11,0x11,0x11,0x11,0x11,0x1F,0x00};
const uint8_t  ch_Lleno[8]  = {0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x1F,0x00};
const uint8_t  ch_Select[8] = {0x04,0x0E,0x1F,0x04,0x04,0x04,0x04,0x00};
const uint8_t  ch_Back[8]   = {0x04,0x08,0x1F,0x09,0x05,0x01,0x01,0x00};


char buffer[16];

uint8_t contID=1;
uint16_t ID_HUELLAS;
uint32_t contOK=0,contDelete=0;
uint8_t mem=0;
uint8_t suma=0;
uint8_t modo=0;
uint8_t flagMatch=0;
uint8_t flagEnroll=0;
uint8_t flagEnroll_Enroll=0;
uint8_t flagDelete=0;
uint8_t flagSG=0;
uint8_t flagDeleteAll=0;
uint8_t flagYES=0;
uint8_t flagInicio=0;

uint8_t numRele=1;
uint8_t idRele=0;
uint8_t relays[13];
uint16_t Huella_Rele_X;
uint8_t flag_16SPACES=0;
uint8_t flag_16SPACES_Delete=0;
uint32_t contTiempoHuella=0;

uint16_t ADC_BTN; 

//Detecta el valor ADC(0-1023) de los pulsadores B1 B2 B3 B4 B5 que van al pin AN0 y los identifica como 1,2,3,4,5,0,6
uint16_t BTN_PRESS(void){
    uint16_t adc_value_button;
    uint16_t adc_button;
    adc_value_button = ADC_Read(0);
    //__delay_ms(100); 
    if(adc_value_button > B1_I && adc_value_button < B1_F){
        adc_button = 1;
    }else if(adc_value_button > B2_I && adc_value_button < B2_F){
        adc_button = 2;
    }else if(adc_value_button > B3_I && adc_value_button < B3_F){
        adc_button = 3;
    }else if(adc_value_button > B4_I && adc_value_button < B4_F){
        adc_button = 4;
    }else if(adc_value_button > B5_I && adc_value_button < B5_F){
        adc_button = 5;
    }else if(adc_value_button > B5_B4_I && adc_value_button < B5_B4_F){
        adc_button = 54;
    }else if(adc_value_button > B5_B3_I && adc_value_button < B5_B3_F){
        adc_button = 53;
    }else{
        adc_button = 0;
    }
     
    return adc_button;
}

//Funcion para recorrer y seleccionar las 16 huellas de cada rele a grabar o eliminar
void ControlButtonSelect(void){//funcion para aumentar o reducir el idRele
    if(BTN_PRESS()==2){ 
        __delay_ms(180);             
        idRele++;
        if(idRele>15) idRele=15; 
        
        LCD_I2C_WriteText(1,0,"                "); 
        //sprintf(buffer, "%4i",idRele);
        //LCD_I2C_WriteText(1,0,buffer); 
        
        if(idRele>=0 && idRele<4)   LCD_I2C_WriteText(1,idRele,"1");
        if(idRele>=4 && idRele<8)   LCD_I2C_WriteText(1,idRele,"2");
        if(idRele>=8 && idRele<12)  LCD_I2C_WriteText(1,idRele,"3");
        if(idRele>=12 && idRele<16) LCD_I2C_WriteText(1,idRele,"4");
        //LCD_I2C_CGRAM_WriteChar(1,RELE_1_ID[rele-1],SELECT);          
    }

    if(BTN_PRESS()==1){
        __delay_ms(180);
        idRele--;
        if(idRele>15 && idRele<=255) idRele=0;     
        
        LCD_I2C_WriteText(1,0,"                "); 
        //sprintf(buffer, "%4i",idRele);
        //LCD_I2C_WriteText(1,0,buffer);  
        
            
        if(idRele>=0 && idRele<4)   LCD_I2C_WriteText(1,idRele,"1");
        if(idRele>=4 && idRele<8)   LCD_I2C_WriteText(1,idRele,"2");
        if(idRele>=8 && idRele<12)  LCD_I2C_WriteText(1,idRele,"3");
        if(idRele>=12 && idRele<16) LCD_I2C_WriteText(1,idRele,"4");
        //LCD_I2C_CGRAM_WriteChar(1,RELE_1_ID[rele-1],SELECT);*/     
    }    
}

//Funcion para seleccionar del rele1 al rele12 y admin
void ControlButtonRele(void){
    if(BTN_PRESS()==2){ 
        __delay_ms(180);
        numRele++;
        LCD_I2C_WriteText(1,0,"                "); 
        if(numRele>13)numRele=1;           
    }

    if(BTN_PRESS()==1){
        __delay_ms(180);
        numRele--;
        LCD_I2C_WriteText(1,0,"                "); 
        if(numRele<1)numRele=13;      
    } 
}
//Funcion para dibujar los cuadros de visualizacion de la huellas, 16: para rele1 a rele12     4:para admin
void FILL_FINGERS(uint8_t cantHuellasPorRele){
    for(uint8_t i=1; i <= cantHuellasPorRele; i++){
        if(eeprom_readx( i+16*(numRele-1) ) == 0){
            LCD_I2C_CGRAM_WriteChar(0,i-1,VACIO);
        }
        if(eeprom_readx( i+16*(numRele-1) ) == 1){
            LCD_I2C_CGRAM_WriteChar(0,i-1,LLENO);
        }                      
    }
}
//Funcion para generar sonido parpadeante en el buzzer, cantidad de veces y tiempo en milisegundos
void SOUND_BUZZER_OK(void){
    uint16_t veces = CantidadVeceSonidoBuzzer;
    uint16_t tiempo = tiempoSonidoBuzzerOk;
    for(uint16_t i=0; i<veces; i++){
        BUZZER=1;
        for(uint16_t i=0; i<tiempo; i++) __delay_ms(1);
        BUZZER=0;
        for(uint16_t i=0; i<tiempo; i++) __delay_ms(1);   
    }   
}

//Funcion para dejar sonando el buzzer por un tiempo(en milisegundos) modificable
void SOUND_BUZZER_ERROR(void){    
    uint16_t tiempo = tiempoSonidoBuzzerError;
    BUZZER=1;
    for(uint16_t i=0; i<tiempo; i++) __delay_ms(1);
    BUZZER=0;
}
//Funcion para encender todos los reles
void ON_RELE(uint8_t rele){
    switch(rele){
        case 1 : RELE1=1;  break;
        case 2 : RELE2=1;  break;
        case 3 : RELE3=1;  break;
        case 4 : RELE4=1;  break;
        case 5 : RELE5=1;  break;
        case 6 : RELE6=1;  break;
        case 7 : RELE7=1;  break;
        case 8 : RELE8=1;  break;
        case 9 : RELE9=1;  break;
        case 10: RELE10=1; break;
        case 11: RELE11=1; break;
        case 12: RELE12=1; break;
        case 13: RELE13=1; break;   
    }
}
//Funcion para apagar todos los reles
void OFF_RELE(uint8_t rele){
    switch(rele){
        case 1 : RELE1=0;  break;
        case 2 : RELE2=0;  break;
        case 3 : RELE3=0;  break;
        case 4 : RELE4=0;  break;
        case 5 : RELE5=0;  break;
        case 6 : RELE6=0;  break;
        case 7 : RELE7=0;  break;
        case 8 : RELE8=0;  break;
        case 9 : RELE9=0;  break;
        case 10: RELE10=0; break;
        case 11: RELE11=0; break;
        case 12: RELE12=0; break;
        case 13: RELE13=0; break;   
    }
}
//Encender todos los reles
void ON_ALL_RELES(void){
    RELE1=1;RELE2=1;RELE3=1;RELE4=1;RELE5=1;RELE6=1;RELE7=1;RELE8=1;RELE9=1;RELE10=1;RELE11=1;RELE12=1;RELE13=1; 
}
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
    
    //En el programa de PICKIT3 desmarcar la casilla ENABLE (EEPROM DATA) de la parte inferior izquierda
    //Subir solo la primera vez y luego mantener este codigo comentado
    //for(uint8_t i=0; i<=200; i++) eeprom_writex(i,0); 
    
    ADC_Init(TAD_8,FOSC_4,0x1E);//Inicio el ADC con el pin AN3=VREF=3.3V para tener valores correctos de ADC al momento de calibrar los pulsadores 
      
    //Verifica si inicia conectado el display LCD
    if(LCD_DETECT){//Si detecta el display LCD
        LCD_I2C_Init();
        LCD_I2C_CGRAM_CreateChar(0, ch_Vacio);
        LCD_I2C_CGRAM_CreateChar(1, ch_Lleno);
        LCD_I2C_CGRAM_CreateChar(2, ch_Select);
        LCD_I2C_CGRAM_CreateChar(3, ch_Back);
        
        Fingerprint_Init(57600); 
        
        LCD_I2C_WriteText(0,0,mensajeInicial_L1);
        LCD_I2C_WriteText(1,0,mensajeInicial_L2); 
        __delay_ms(1000); 
        //LCD_I2C_ClearText(); 
        VfyPwd();showLCD_VfyPwd();
        ReadSysParameters();showLCD_ReadSysPara();     
        LCD_I2C_ClearText();
        modo = MODE_CONFIG;
             
    }else{//Si no detecta el display LCD 
        
        PIN_LCD_ON=1;//apago el display
        Fingerprint_Init(57600); 
        
        if(!VfyPwd()){
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
            __delay_ms(1000);
            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);
        }else{
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
            while(1);
        }
       
        ReadSysParameters();
        modo = MODE_NORMAL;  
        __delay_ms(1000);
    }
    
    while(1){  
   
        __delay_ms(1);
        ////////////////////// MODO CONFIGURACION DE HUELLAS ///////////////////
        if(modo == MODE_CONFIG){
            
            while(BTN_PRESS()!=5 && flagInicio==0){                  
                LCD_I2C_WriteText(0,0,"SELECCIONE RELAY");         
                if(numRele==13){
                    LCD_I2C_WriteText(1,0,"      ADMIN     ");
                }else{
                    sprintf(buffer,"       %2d",numRele);
                    LCD_I2C_WriteText(1,0,buffer);
                }         
                ControlButtonRele();              
            }
            
            flagInicio=1;
            /////////////////////////////////
            if(numRele==13){
                LCD_I2C_WriteText(0,0,"1Buscar 2Guardar");
                LCD_I2C_WriteText(1,0,"3Elimin 4Atras");
                LCD_I2C_CGRAM_WriteChar(1,14,BACK);
                LCD_I2C_WriteText(1,15," ");
            }else{
                LCD_I2C_WriteText(0,0,"1------ 2Guardar");
                LCD_I2C_WriteText(1,0,"3Elimin 4Atras");
                LCD_I2C_CGRAM_WriteChar(1,14,BACK);
                LCD_I2C_WriteText(1,15," ");
            }

            /////////////////// 1.MATCH FINGER //////////////////////////
            if(BTN_PRESS()==1 && numRele==13){
                LCD_I2C_ClearText(); 
                LCD_I2C_WriteText(0,0,"COLOQUE EL DEDO!"); 
                LCD_I2C_WriteText(1,0,"................"); 
                
                while(flagMatch==0){              
                    ////////////////////  F_GenImg() /////////////////////////////////////////////////////////
                    fingerLEDControl(FINGERPRINT_LED_FLASHING, 240, FINGERPRINT_LED_PURPLE,0);
                    static uint8_t f_detect[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x01,0x00,0x05};  
                    do{  
                        sendPackComand(f_detect,12);posDatosRX=0;
                        while(posDatosRX!=11); //espera a recibir los 12bytes de respuesta del Fingerprint para inmediatamente enviar otra vez f_detected
                        __delay_us(300);//tiempo necesario de espera para el funcionamiento correcto, visto con un analizador logico        
                        if(BTN_PRESS()==4){
                            respFingerprint[9]=0;
                            flagMatch=1;
                        }
                    }while(respFingerprint[9]!=0); 
                   ////////////////////////////////////////////////////////////////////////////////////////////
                    if(flagMatch==0){
                        fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_PURPLE,0);
                        //LCD_I2C_ClearText(); 
                        //LCD_I2C_WriteText(0,0,"COLOQUE EL DEDO!"); 
                        //LCD_I2C_WriteText(1,0,"HUELLA DETECTADA");                      
                        //__delay_ms(1000);

                        F_Img2Tz_1();      
                        F_Search();
                        Huella_Rele_X = showLCD_F_Search();
                        
                        //Extraemos el ID de la huella detectada y comparamos si esta en el numero de rele respectivo
                        // HUELLA DEL 1    AL 16   --> RELE 1
                        // HUELLA DEL 17   AL 32   --> RELE 2
                        // HUELLA DEL 33   AL 48   --> RELE 3
                        // HUELLA DEL 49   AL 64   --> RELE 4
                        // HUELLA DEL 65   AL 80   --> RELE 5
                        // HUELLA DEL 81   AL 96   --> RELE 6
                        // HUELLA DEL 97   AL 112  --> RELE 7
                        // HUELLA DEL 113  AL 128  --> RELE 8
                        // HUELLA DEL 129  AL 144  --> RELE 9
                        // HUELLA DEL 145  AL 160  --> RELE 10
                        // HUELLA DEL 161  AL 176  --> RELE 11
                        // HUELLA DEL 177  AL 192  --> RELE 12
                        
                        // HUELLA DEL 193 AL  196  --> ADMINISTRADORES
                        
                        if(Huella_Rele_X>=1 && Huella_Rele_X<=192){
                            //formula para saber el numero de rele a partir del ID
                            Huella_Rele_X = (uint8_t)((Huella_Rele_X + 15)/16);
                            LCD_I2C_ClearText();                     
                            LCD_I2C_WriteText(0,0,"DISPONIBLE PARA ");
                            sprintf(buffer,"  ABRIR RELE%2d  ",Huella_Rele_X);
                            LCD_I2C_WriteText(1,0,buffer); 
                            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
                            SOUND_BUZZER_OK();
                            while(BTN_PRESS()!=5); 
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);     
                        }else if(Huella_Rele_X>=193 && Huella_Rele_X<=196){
                            switch(Huella_Rele_X){
                                case 193: LCD_I2C_WriteText(0,0,"    HUELLA DE   ");
                                          LCD_I2C_WriteText(1,0,"ADMINISTRADOR  1"); break;
                                case 194: LCD_I2C_WriteText(0,0,"    HUELLA DE   ");
                                          LCD_I2C_WriteText(1,0,"ADMINISTRADOR  2"); break;
                                case 195: LCD_I2C_WriteText(0,0,"    HUELLA DE   ");
                                          LCD_I2C_WriteText(1,0,"ADMINISTRADOR  3"); break;
                                case 196: LCD_I2C_WriteText(0,0,"    HUELLA DE   ");
                                          LCD_I2C_WriteText(1,0,"ADMINISTRADOR  4"); break;                      
                            }
                            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);   
                            SOUND_BUZZER_OK();
                            while(BTN_PRESS()!=5); 
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);                    
                        }else{
                            LCD_I2C_ClearText(); 
                            LCD_I2C_WriteText(0,0," NO DISPONIBLE  ");
                            LCD_I2C_WriteText(1,0,"PARA ABRIR RELES");
                            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
                            SOUND_BUZZER_ERROR();
                            while(BTN_PRESS()!=5); 
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_RED,0);          
                        }
                        
                        //formula para asignar el ID(0-200) de la huella, a partir del numero de rele
                        //if(Huella_Rele_X >= (1 + 16*(numRele-1)) && Huella_Rele_X <= numRele*16 && numRele!=13){

                        flagMatch = 1;
                    }else{
                        fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                        __delay_ms(500);
                    }                 
                }//end while(flagMatch==0)
                flagMatch = 0;
                
            }//end if(B1)       

            /////////////////// 2.ENROLL FINGER //////////////////////////
            if(BTN_PRESS()==2){  
                __delay_ms(200);
                LCD_I2C_ClearText();
                
                while(BTN_PRESS()!=5 && flagEnroll == 0){                      
            
                    if(flag_16SPACES==0){//hace solo una vez todo lo que esta aqui
                        if(numRele==13) FILL_FINGERS(4);
                        else            FILL_FINGERS(16);
                        
                        //LCD_I2C_CGRAM_WriteChar(1,0,SELECT);
                        idRele=0;
                        LCD_I2C_WriteText(1,0,"1");
                        flag_16SPACES=1;
                    }
      
                    ControlButtonSelect();
                    if(BTN_PRESS()==4) flagEnroll = 1;
   
                }
                
                if(flagEnroll == 0){
                    //idRele va de 0 a 15 para moverse por las columnas del lcd, por eso le aumento 1
                    //para iniciar del ID 1 y no del cero
                    idRele = (idRele + 1) + (16 * (numRele-1));
                    
                    LCD_I2C_ClearText();  
                    LCD_I2C_WriteText(0,0,"COLOQUE EL DEDO!"); 
                    LCD_I2C_WriteText(1,0,"................"); 

                    //F_GenImg();
  
                    while(flagEnroll_Enroll==0){              
                        ////////////////////  F_GenImg() /////////////////////////////////////////////////////////
                        fingerLEDControl(FINGERPRINT_LED_FLASHING, 240, FINGERPRINT_LED_PURPLE,0);
                        static uint8_t f_detect[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x01,0x00,0x05};  
                        do{  
                            sendPackComand(f_detect,12);posDatosRX=0;
                            while(posDatosRX!=11); //espera a recibir los 12bytes de respuesta del Fingerprint para inmediatamente enviar otra vez f_detected
                            __delay_us(300);//tiempo necesario de espera para el funcionamiento correcto, visto con un analizador logico        
                            if(BTN_PRESS()==4){
                                respFingerprint[9]=0;
                                flagEnroll_Enroll=1;
                            }
                        }while(respFingerprint[9]!=0); 
                        ////////////////////////////////////////////////////////////////////////////////////////////
                        if(flagEnroll_Enroll==0){
                            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_PURPLE,0);
                            //LCD_I2C_ClearText(); 
                            //LCD_I2C_WriteText(0,0,"COLOQUE EL DEDO!"); 
                            //LCD_I2C_WriteText(1,0,"HUELLA DETECTADA");
                            //__delay_ms(1000);

                            F_Img2Tz_1(); 

                            LCD_I2C_ClearText();
                            LCD_I2C_WriteText(0,0," QUITE EL DEDO! "); 
                            LCD_I2C_WriteText(1,0,"                ");
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                            __delay_ms(1500);

                            LCD_I2C_ClearText();
                            LCD_I2C_WriteText(0,0,"COLOQUE EL DEDO!"); 
                            LCD_I2C_WriteText(1,0,"    OTRA VEZ    "); 

                            F_GenImg();
                            F_Img2Tz_2(); 
                            F_RegModel();     
                            F_Store(idRele);
                            showLCD_F_Store(idRele);
                            
                            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
                            SOUND_BUZZER_OK();
                            while(BTN_PRESS()!=5);                      
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                            
                            __delay_ms(20);
                            flagEnroll_Enroll = 1;
                            eeprom_writex(idRele,1);//grabo la huella, la pongo a 1 
                            __delay_ms(20);
                        }else{
                            fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                            __delay_ms(500);
                        } 
                    }//end while(flagEnroll_Enroll==0)
                    flagEnroll_Enroll = 0;
                    flag_16SPACES=0;
                
                }else{                 
                    flagEnroll = 0;
                    flag_16SPACES=0;
                    __delay_ms(500);
                }
                
            }//end if(B2)

            /////////////////// 3.DELETE FINGER //////////////////////////
            if(BTN_PRESS()==3){
                __delay_ms(200);
                LCD_I2C_ClearText();

                while(BTN_PRESS()!=5 && flagDelete == 0){ 
              
                    if(flag_16SPACES_Delete==0){//hace solo una vez todo lo que esta aqui
                        //lleno los espacios para la visualizacion de las huellas de los reles
                        //16 huellas para rele del 1 al 12  y 4 huella para los administradores
                        if(numRele==13) FILL_FINGERS(4);
                        else            FILL_FINGERS(16);
                                             
                        idRele=0;
                        LCD_I2C_WriteText(1,0,"1");
                        flag_16SPACES_Delete=1;
                    }
      
                    ControlButtonSelect();
                    if(BTN_PRESS()==4) flagDelete = 1;       
                }
                
                if(flagDelete == 0){
                    idRele = (idRele + 1) + (16 * (numRele-1));
                    F_DeletChar(idRele);
                    showLCD_F_DeletChar(idRele);                
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
                    SOUND_BUZZER_OK();
                    __delay_ms(1000);
                    while(BTN_PRESS()!=5);                       
                    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                            
                    __delay_ms(20);
                    flag_16SPACES_Delete=0;
                    eeprom_writex(idRele,0);//elimino la huella, la pongo a cero
                    __delay_ms(20);
   
                }else{
                    flag_16SPACES_Delete=0;
                    flagDelete = 0;
                    __delay_ms(500);
                }
            }    
            
            /////////////////// PULSADOR 4: ATRAS //////////////////////////
            if(BTN_PRESS()==4){
                LCD_I2C_ClearText();
                flagInicio = 0;
                __delay_ms(10);
            }
            
            /////////////////// PULSADOR 5 Y 3 (CANTIDAD DE USUARIOS) //////////////////////////
            if(BTN_PRESS()==53){
                F_TemplateNum();
                showLCD_F_TemplateNum();
                SOUND_BUZZER_OK();
                __delay_ms(700);
                
                while(BTN_PRESS()!=5);                       
                fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0); 
            } 
            
            /////////////////// PULSADOR 5 Y 4 (ELIMINAR TODO) ////////////////////////// 
            if(BTN_PRESS()==54){
                flagYES=0;
                LCD_I2C_ClearText();
                LCD_I2C_WriteText(0,0," ELIMINAR TODAS ");
                LCD_I2C_WriteText(1,0,"LAS HUELLAS? *NO");
                __delay_ms(1300);
                
                while(BTN_PRESS()!=5 && flagDeleteAll==0){

                    if(BTN_PRESS()==1){
                        flagYES=1;
                        //LCD_I2C_WriteText(1,0,"*YES  NO");
                        LCD_I2C_WriteText(1,0,"LAS HUELLAS? *SI");      
                    }
                    
                    if(BTN_PRESS()==2){ 
                        //LCD_I2C_WriteText(1,0," YES *NO");
                        LCD_I2C_WriteText(1,0,"LAS HUELLAS? *NO");
                        flagYES=0;
                    }
                    
                    if(BTN_PRESS()==4) flagDeleteAll = 1;   
                }
                
                if(flagDeleteAll == 0 && flagYES==1){
                    for(uint8_t i=0; i<=250; i++) eeprom_writex(i,0);//pongo a 0 toda la eeprom
                    F_Empty();      
                    showLCD_F_Empty(); 
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0); 
                    SOUND_BUZZER_OK();
                    __delay_ms(700);

                    while(BTN_PRESS()!=5);                       
                    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                }
                
                if(flagDeleteAll == 0 && flagYES==0){
                    LCD_I2C_ClearText();
                    LCD_I2C_WriteText(0,0,"   HUELLAS NO   ");
                    LCD_I2C_WriteText(1,0,"   ELIMINADAS   "); 
   
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0); 
                    SOUND_BUZZER_ERROR();
                    __delay_ms(1000);
                    
                    while(BTN_PRESS()!=5);                       
                    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
                }
                
                if(flagDeleteAll == 1){               
                    flagDeleteAll = 0;
                    __delay_ms(500);
                }
     
            }//end if(BTN_PRESS()==45){   
        }
        
        ////////////////////// MODO DE FUNCIONAMIENTO NORMAL(SIN PANTALLA) ///////////////////
        if(modo == MODE_NORMAL){
            
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
            fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);

            while(!IRQ){//CUANDO SE COLOCA EL DEDO IRQ=0V, CUANDO ESTA LIBRE IRQ=3V
                ID_HUELLAS = getFingerprintID();
                
                if(ID_HUELLAS>0 && ID_HUELLAS<=192){//Si son las huellas grabadas entonces se puede activar del rele1 al rele13
                    //formula para saber el numero de rele a partir del ID
                    numRele = (uint8_t)((ID_HUELLAS + 15)/16);
                    flagSG=1;
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0); 
                    SOUND_BUZZER_OK();
                    
                    while(flagSG){
                        ON_RELE(numRele);
                        ON_RELE(13);
                        __delay_ms(tiempoRele1_12);
                        OFF_RELE(numRele);
                        OFF_RELE(13);
                        flagSG=0;
                        
                        /*
                        contTiempoHuella++;
                        //200000 = 1seg aprox
                        if(!B_SG && contTiempoHuella>800000 ){//si no se presiona y pasaron mas de 4 segundos
                            ON_RELE(numRele);                          
                            __delay_ms(tiempoRele1_12);
                            OFF_RELE(numRele);
                            contTiempoHuella=0;
                            flagSG=0;
                        }
                        if(B_SG && contTiempoHuella<=800000){//si se presiona y pasaron menos de 4 segundos
                            ON_RELE(13);
                            __delay_ms(tiempoRele13);
                            OFF_RELE(13);
                            contTiempoHuella=0;
                            flagSG=0;
                        }*/                      
                    }
                    
                fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);
                    
                }else if(ID_HUELLAS>=193 && ID_HUELLAS<=196){//Si son las huellas de admin entonces activa todos los reles
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_BLUE,0);
                    SOUND_BUZZER_OK();
                    ON_ALL_RELES();
                    __delay_ms(tiempoTodosReles);
                    OFF_ALL_RELES();   
                    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_BLUE,0);
                }else{ 
                    OFF_ALL_RELES();
                    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_RED,0);
                    SOUND_BUZZER_ERROR();
                    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_RED,0);
                }
            }//end while(!IRQ)
         }  
        
    }//end while(1)             
}//end void main