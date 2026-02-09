// Iniciando el 12 de Julio de 2024, 5:22 PM
// Culminado el 
#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"

#include "LCD_I2C.h"
#include "EEPROM.h"
#include "ADC.h"
#include "TIMERS_INTERRUPT.h"
#include <string.h>

/**************** PINES ENTRADAS Y SALIDAS **********************/
#define PRSOST_FREQ     PORTAbits.RA0//AN0
#define TERMOST_RES     PORTAbits.RA1//AN1

#define AVANCE          PORTAbits.RA2
#define RETROCEDER      PORTAbits.RA3
#define START_STOP      PORTAbits.RA4
#define SEG_PUERTA      PORTAbits.RA5

#define INDUCT_MOV      PORTEbits.RE0////////////////////////////////////////////////

#define R_IZQUIERDA     LATBbits.LB2
#define R_EXPRIMIR      LATBbits.LB3
#define R_DESAGUE       LATBbits.LB4

#define R_A_CALIENTE    LATDbits.LD0
#define R_A_FRIA        LATDbits.LD1
#define R_DETERGENTE    LATDbits.LD2
#define BUZZER          LATDbits.LD3
#define R_ENJUAGE       LATDbits.LD4
#define R_CONT_CICLOS   LATDbits.LD5
#define R_DERECHA       LATDbits.LD6
#define R_TRANCADOR     LATDbits.LD7

/******** MACROS ******/
#define MAX_LENGTH 20
#define LCD_ROW 4

#define true  1
#define false 0

#define ENTRAR 1
#define SALIR  0

#define BACK   0
#define SELECT 1
#define RIGTH  2

#define ATRAS 0
#define OPCN1 1
#define OPCN2 2
#define OPCN3 3
#define OPCN4 4
#define OPCN5 5
#define OPCN6 6
#define OPCN7 7
#define OPCN8 8

#define OPCN_SI 2
#define OPCN_NO 3

#define CERRAR 1
#define ABRIR  0

uint32_t millis_count=0, t2=0, contador_ciclos=0, contador_giro=0, tiempo_recurrido=0;
uint32_t contador_lavado_1min=0, contador_enguaje3_1min=0;
uint16_t _PRSOST_FREQ; 
uint16_t _TERMOST_RES;
uint8_t btnpress = false;
uint8_t fila=0;
uint8_t filaAnterior;

uint16_t tiempoTotalMinutos=2;
uint8_t antes_prelavado=0;
uint8_t inicio_prelavado=0;

uint8_t flag_trancador=0;
uint8_t ciclo_terminado=0;

char buff[20];
char linea1[MAX_LENGTH];
char linea2[MAX_LENGTH];
char linea3[MAX_LENGTH];
char linea4[MAX_LENGTH];
/************************* TEXTOS DE TODO EL MENU DE OPCIONES *****************/

/********************************* PAG0 ***************************************/
char *pag0[] = {" PROYECTO LAVADORA ",
                "LAVADO GENERAL",
                "MENU DE OPCIONES",
                "                   "};
uint8_t size_pag0 = sizeof(pag0) / sizeof(pag0[0]);

    /*************************** pag1_2  **************************************/
    char *pag1_1[] = {"  INICIAR LAVADO   ",
                      "  LAVADO GENERAL?  ",
                      "SI                 ",
                      "NO                 "};
    uint8_t size_pag1_1 = sizeof(pag1_1) / sizeof(pag1_1[0]);
    
        /********************************* PAG0 ***************************************/
        char *pag_Llenado[] = {"                   ",
                               "                   ",
                               "                   ",
                               "                   "};
        uint8_t size_pag_Llenado = sizeof(pag_Llenado) / sizeof(pag_Llenado[0]);

    /*************************** pag1_2  **************************************/
    char *pag1_2[] = {"Atras",
                      "SELECCIONAR LAVADO",
                      "CONFIGURAR LAVADOS",
                      "                   "};
    uint8_t size_pag1_2 = sizeof(pag1_2) / sizeof(pag1_2[0]);

        /************************* pag1_1_11 **********************************/
        char *pag1_2_11[] = {"Atras",
                             "LAVADO 1",
                             "LAVADO 2",
                             "LAVADO 3"};
        char *pag1_2_12[] = {"LAVADO 4",
                             "LAVADO 5",
                             "CONFIG 1",
                             "CONFIG 2"};
        uint8_t size_pag1_2_12 = sizeof(pag1_2_12) / sizeof(pag1_2_12[0]);
        uint8_t size_pag1_2_11 = sizeof(pag1_2_11) / sizeof(pag1_2_11[0]);
        
        /************************* pag1_1_21 **********************************/
        char *pag1_2_21[] = {"Atras",
                             "CONFIG 1",
                             "CONFIG 2",
                             "LAVADO GENERAL"};
//        char *pag1_1_22[] = {"LAVADO 4",
//                             "LAVADO 5",
//                             "CONFIG 1",
//                             "CONFIG 2"};
        uint8_t size_pag1_2_21 = sizeof(pag1_2_21) / sizeof(pag1_2_21[0]);
//        uint8_t size_pag1_1_22 = sizeof(pag1_1_22) / sizeof(pag1_1_22[0]);


            /************************** pag1_1_2_11 ***************************/
            char *pag1_2_2_11[] = {"Atras         ",
                                   "CICLO PRELAVA:",
                                   "CICLO LAVADO :",
                                   "CICLO ENGUAJ1:"};
            char *pag1_2_2_12[] = {"CICLO ENGUAJ2:",
                                   "CICLO ENGUAJ3:",
                                   "CICLO EXPRIMI:",
                                   "                   "};           
            uint8_t size_pag1_2_2_11 = sizeof(pag1_2_2_11) / sizeof(pag1_2_2_11[0]);
            uint8_t size_pag1_2_2_12 = sizeof(pag1_2_2_12) / sizeof(pag1_2_2_12[0]);
            
                /*********************** pag1_1_2_61_1 ************************/
                char *pag1_2_2_11_1[] = {"Atras             ",
                                         "PRELAVADO:",
                                         "AGUA     :",
                                         "NIVEL    :"}; 
                char *pag1_2_2_11_2[] = {"TIEMPO   :",
                                         "                   ",
                                         "                   ",
                                         "                   "}; 
                uint8_t size_pag1_2_2_11_1 = sizeof(pag1_2_2_11_1) / sizeof(pag1_2_2_11_1[0]);
                uint8_t size_pag1_2_2_11_2 = sizeof(pag1_2_2_11_2) / sizeof(pag1_2_2_11_2[0]);

/************* Iconos personalizados para el display LCD20x4 ******************/
const uint8_t ch_Select[] = {0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08, 0x00};
const uint8_t ch_Back[]   = {0x04, 0x0E, 0x1F, 0x04, 0x1C, 0x00, 0x00, 0x00};
const uint8_t ch_Right[]  = {0x00, 0x04, 0x02, 0x1F, 0x02, 0x04, 0x00, 0x00};

uint8_t menu_pag0 = 1;
uint8_t menu_pag1_1 = 0;
    uint8_t menu_pag1_1_1 = 0;
    uint8_t menu_pag1_2_1 = 0;      
        uint8_t menu_pag1_1_1_1 = 0;
        
        /**********************************************************************/
        uint8_t menu_pag1_1_2_11 = 0;//CONFIG1 
            uint8_t menu_pag1_1_2_11_1 = 0;//CONFIG1-PRELAVADO
            uint8_t menu_pag1_1_2_11_2 = 0;//CONFIG1-LAVADO
            uint8_t menu_pag1_1_2_11_3 = 0;//CONFIG1-ENGUAJ1
            uint8_t menu_pag1_1_2_11_4 = 0;//CONFIG1-ENGUAJ2
            uint8_t menu_pag1_1_2_11_5 = 0;//CONFIG1-ENGUAJ3
            uint8_t menu_pag1_1_2_11_6 = 0;//CONFIG1-EXPRIMIDO
                //CONFIG1 - PRELAVADO 
                uint8_t flag_pag1_1_2_11_1=0, PREL_pag1_1_2_11_1=0;
                uint8_t flag_pag1_1_2_11_2=0, AGUA_pag1_1_2_11_2=0;
                uint8_t flag_pag1_1_2_11_3=0, NIVE_pag1_1_2_11_3=0;
                uint8_t flag_pag1_1_2_11_4=0, TIEM_pag1_1_2_11_4=0;
                //CONFIG1 - LAVADO
                uint8_t flag_pag1_1_2_12_1=0, PREL_pag1_1_2_12_1=0;
                uint8_t flag_pag1_1_2_12_2=0, AGUA_pag1_1_2_12_2=0;
                uint8_t flag_pag1_1_2_12_3=0, NIVE_pag1_1_2_12_3=0;
                uint8_t flag_pag1_1_2_12_4=0, TIEM_pag1_1_2_12_4=0;
                //CONFIG1 - ENGUAJE1
                uint8_t flag_pag1_1_2_13_1=0, PREL_pag1_1_2_13_1=0;
                uint8_t flag_pag1_1_2_13_2=0, AGUA_pag1_1_2_13_2=0;
                uint8_t flag_pag1_1_2_13_3=0, NIVE_pag1_1_2_13_3=0;
                uint8_t flag_pag1_1_2_13_4=0, TIEM_pag1_1_2_13_4=0;
                //CONFIG1 - ENGUAJE2
                uint8_t flag_pag1_1_2_14_1=0, PREL_pag1_1_2_14_1=0;
                uint8_t flag_pag1_1_2_14_2=0, AGUA_pag1_1_2_14_2=0;
                uint8_t flag_pag1_1_2_14_3=0, NIVE_pag1_1_2_14_3=0;
                uint8_t flag_pag1_1_2_14_4=0, TIEM_pag1_1_2_14_4=0;
                //CONFIG1 - ENGUAJE3
                uint8_t flag_pag1_1_2_15_1=0, PREL_pag1_1_2_15_1=0;
                uint8_t flag_pag1_1_2_15_2=0, AGUA_pag1_1_2_15_2=0;
                uint8_t flag_pag1_1_2_15_3=0, NIVE_pag1_1_2_15_3=0;
                uint8_t flag_pag1_1_2_15_4=0, TIEM_pag1_1_2_15_4=0;
                //CONFIG1 - EXPRIMIDO
                uint8_t flag_pag1_1_2_16_1=0, PREL_pag1_1_2_16_1=0;
                uint8_t flag_pag1_1_2_16_2=0, AGUA_pag1_1_2_16_2=0;
                uint8_t flag_pag1_1_2_16_3=0, NIVE_pag1_1_2_16_3=0;
                uint8_t flag_pag1_1_2_16_4=0, TIEM_pag1_1_2_16_4=0;
                
        /**********************************************************************/
        uint8_t menu_pag1_1_2_21 = 0;//CONFIG2
            uint8_t menu_pag1_1_2_21_1 = 0;//CONFIG2-PRELAVADO
            uint8_t menu_pag1_1_2_21_2 = 0;//CONFIG2-LAVADO
            uint8_t menu_pag1_1_2_21_3 = 0;//CONFIG2-ENGUAJ1
            uint8_t menu_pag1_1_2_21_4 = 0;//CONFIG2-ENGUAJ2
            uint8_t menu_pag1_1_2_21_5 = 0;//CONFIG2-ENGUAJ3
            uint8_t menu_pag1_1_2_21_6 = 0;//CONFIG2-EXPRIMIDO
                //CONFIG2 - PRELAVADO 
                uint8_t flag_pag1_1_2_21_1=0, PREL_pag1_1_2_21_1=0;
                uint8_t flag_pag1_1_2_21_2=0, AGUA_pag1_1_2_21_2=0;
                uint8_t flag_pag1_1_2_21_3=0, NIVE_pag1_1_2_21_3=0;
                uint8_t flag_pag1_1_2_21_4=0, TIEM_pag1_1_2_21_4=0;
                //CONFIG2 - LAVADO
                uint8_t flag_pag1_1_2_22_1=0, PREL_pag1_1_2_22_1=0;
                uint8_t flag_pag1_1_2_22_2=0, AGUA_pag1_1_2_22_2=0;
                uint8_t flag_pag1_1_2_22_3=0, NIVE_pag1_1_2_22_3=0;
                uint8_t flag_pag1_1_2_22_4=0, TIEM_pag1_1_2_22_4=0;
                //CONFIG2 - ENGUAJE1
                uint8_t flag_pag1_1_2_23_1=0, PREL_pag1_1_2_23_1=0;
                uint8_t flag_pag1_1_2_23_2=0, AGUA_pag1_1_2_23_2=0;
                uint8_t flag_pag1_1_2_23_3=0, NIVE_pag1_1_2_23_3=0;
                uint8_t flag_pag1_1_2_23_4=0, TIEM_pag1_1_2_23_4=0;
                //CONFIG2 - ENGUAJE2
                uint8_t flag_pag1_1_2_24_1=0, PREL_pag1_1_2_24_1=0;
                uint8_t flag_pag1_1_2_24_2=0, AGUA_pag1_1_2_24_2=0;
                uint8_t flag_pag1_1_2_24_3=0, NIVE_pag1_1_2_24_3=0;
                uint8_t flag_pag1_1_2_24_4=0, TIEM_pag1_1_2_24_4=0;
                //CONFIG2 - ENGUAJE3
                uint8_t flag_pag1_1_2_25_1=0, PREL_pag1_1_2_25_1=0;
                uint8_t flag_pag1_1_2_25_2=0, AGUA_pag1_1_2_25_2=0;
                uint8_t flag_pag1_1_2_25_3=0, NIVE_pag1_1_2_25_3=0;
                uint8_t flag_pag1_1_2_25_4=0, TIEM_pag1_1_2_25_4=0;
                //CONFIG2 - EXPRIMIDO
                uint8_t flag_pag1_1_2_26_1=0, PREL_pag1_1_2_26_1=0;
                uint8_t flag_pag1_1_2_26_2=0, AGUA_pag1_1_2_26_2=0;
                uint8_t flag_pag1_1_2_26_3=0, NIVE_pag1_1_2_26_3=0;
                uint8_t flag_pag1_1_2_26_4=0, TIEM_pag1_1_2_26_4=0;
        /**********************************************************************/
        uint8_t menu_pag1_1_2_31 = 0;//LAVADO GENERAL
            uint8_t menu_pag1_1_2_31_1 = 0;//CONFIG2-PRELAVADO
            uint8_t menu_pag1_1_2_31_2 = 0;//CONFIG2-LAVADO
            uint8_t menu_pag1_1_2_31_3 = 0;//CONFIG2-ENGUAJ1
            uint8_t menu_pag1_1_2_31_4 = 0;//CONFIG2-ENGUAJ2
            uint8_t menu_pag1_1_2_31_5 = 0;//CONFIG2-ENGUAJ3
            uint8_t menu_pag1_1_2_31_6 = 0;//CONFIG2-EXPRIMIDO
                //CONFIG2 - PRELAVADO 
                uint8_t flag_pag1_1_2_31_1=0, PREL_pag1_1_2_31_1=0;
                uint8_t flag_pag1_1_2_31_2=0, AGUA_pag1_1_2_31_2=0;
                uint8_t flag_pag1_1_2_31_3=0, NIVE_pag1_1_2_31_3=0;
                uint8_t flag_pag1_1_2_31_4=0, TIEM_pag1_1_2_31_4=0;
                //CONFIG2 - LAVADO
                uint8_t flag_pag1_1_2_32_1=0, PREL_pag1_1_2_32_1=0;
                uint8_t flag_pag1_1_2_32_2=0, AGUA_pag1_1_2_32_2=0;
                uint8_t flag_pag1_1_2_32_3=0, NIVE_pag1_1_2_32_3=0;
                uint8_t flag_pag1_1_2_32_4=0, TIEM_pag1_1_2_32_4=0;
                //CONFIG2 - ENGUAJE1
                uint8_t flag_pag1_1_2_33_1=0, PREL_pag1_1_2_33_1=0;
                uint8_t flag_pag1_1_2_33_2=0, AGUA_pag1_1_2_33_2=0;
                uint8_t flag_pag1_1_2_33_3=0, NIVE_pag1_1_2_33_3=0;
                uint8_t flag_pag1_1_2_33_4=0, TIEM_pag1_1_2_33_4=0;
                //CONFIG2 - ENGUAJE2
                uint8_t flag_pag1_1_2_34_1=0, PREL_pag1_1_2_34_1=0;
                uint8_t flag_pag1_1_2_34_2=0, AGUA_pag1_1_2_34_2=0;
                uint8_t flag_pag1_1_2_34_3=0, NIVE_pag1_1_2_34_3=0;
                uint8_t flag_pag1_1_2_34_4=0, TIEM_pag1_1_2_34_4=0;
                //CONFIG2 - ENGUAJE3
                uint8_t flag_pag1_1_2_35_1=0, PREL_pag1_1_2_35_1=0;
                uint8_t flag_pag1_1_2_35_2=0, AGUA_pag1_1_2_35_2=0;
                uint8_t flag_pag1_1_2_35_3=0, NIVE_pag1_1_2_35_3=0;
                uint8_t flag_pag1_1_2_35_4=0, TIEM_pag1_1_2_35_4=0;
                //CONFIG2 - EXPRIMIDO
                uint8_t flag_pag1_1_2_36_1=0, PREL_pag1_1_2_36_1=0;
                uint8_t flag_pag1_1_2_36_2=0, AGUA_pag1_1_2_36_2=0;
                uint8_t flag_pag1_1_2_36_3=0, NIVE_pag1_1_2_36_3=0;
                uint8_t flag_pag1_1_2_36_4=0, TIEM_pag1_1_2_36_4=0;
        
    uint8_t menu_pag1_1_2 = 0;
uint8_t menu_pag1_2 = 0;

//TIPOS DE LAVADOS
#define CONFIG1 0
#define CONFIG2 1
#define LAVADOG 2

#define PRELAVADO 0
#define LAVADO    1
#define ENGUAJE1  2
#define ENGUAJE2  3
#define ENGUAJE3  4
#define EXPRIMIDO 5

#define ONOFF     0
#define AGUA      1
#define NIVEL     2
#define TIEMPO    3

#define NIVEL_ALTO       800
#define NIVEL_75         600
#define NIVEL_50         400
#define NIVEL_BAJO       200
#define NIVEL_VACIO       10

#define FRIA     0
#define CALIENTE 1

#define ON  1
#define OFF 0

uint8_t _LAVADO1[6][4]={
    {ON,FRIA    ,1,30},//PRELAVADO 
    {ON,CALIENTE,3,60},//LAVADO
    {ON,FRIA    ,4,90},//ENGUAJE1
    {ON,FRIA    ,2,60},//ENGUAJE2
    {ON,CALIENTE,2,20},//ENGUAJE3
    {ON,FRIA    ,3,30} //EXPRIMIDO
};

uint8_t _LAVADO2[6][4];
uint8_t _LAVADO3[6][4];
uint8_t _LAVADO4[6][4];
uint8_t _LAVADO5[6][4];

uint8_t _CONFIG1[6][4];
uint8_t _CONFIG2[6][4];
uint8_t _LAVADOG[6][4];

void print_Initial_Message(){//Mensaje inicial 
    LCD_I2C_WriteText(0,0,"  MENSAJE INICIAL   ");
    LCD_I2C_WriteText(1,0,"  MENSAJE INICIAL   ");
    LCD_I2C_WriteText(2,0,"  MENSAJE INICIAL   ");
    LCD_I2C_WriteText(3,0,"  MENSAJE INICIAL   ");
}

void selectOption() {  //funcion para leer el pulsador de ok
  if(START_STOP){
    __delay_ms(180);
    btnpress = true;
  }
}

void fn_menu_1vez(uint8_t pos, char *menus[], uint8_t sizemenu) {  // función de desplazamiento de los menús
    
    char *FILAS[LCD_ROW] = {linea1, linea2, linea3, linea4};
    
    for(uint8_t i=0; i<LCD_ROW; i++){
        strncpy(FILAS[i], menus[i], MAX_LENGTH - 1);
        FILAS[i][MAX_LENGTH - 1] = '\0';  // Asegurar que la cadena termine con null    
    }
    
    LCD_I2C_ClearText();
    for(uint8_t i=0; i<LCD_ROW; i++) LCD_I2C_WriteText(i, 1, FILAS[i]);//escribo el nombre de las OPCIONES1,2,3,4 
    for(uint8_t i=0; i<LCD_ROW; i++) LCD_I2C_WriteText(i, 0, " ");//limpio el espacio donde ira SELECT

    if(pos>=0 && pos<=3) LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);
    if(pos>=4 && pos<=7) LCD_I2C_CGRAM_WriteChar(pos-4, 0, SELECT); 
}

void fn_menu(uint8_t pos, char *menus[], uint8_t sizemenu) {  // función de desplazamiento de los menús
    
    char *FILAS[LCD_ROW] = {linea1, linea2, linea3, linea4};
    
    for(uint8_t i=0; i<LCD_ROW; i++){
        strncpy(FILAS[i], menus[i], MAX_LENGTH - 1);
        FILAS[i][MAX_LENGTH - 1] = '\0';  // Asegurar que la cadena termine con null    
    }
    
    //LCD_I2C_ClearText();
    for(uint8_t i=0; i<LCD_ROW; i++) LCD_I2C_WriteText(i, 1, FILAS[i]);//escribo el nombre de las OPCIONES1,2,3,4 
    for(uint8_t i=0; i<LCD_ROW; i++) LCD_I2C_WriteText(i, 0, " ");//limpio el espacio donde ira SELECT
    
    /**************************************************************************/
    /**************************************************************************/
    if(menu_pag0 == 1){//SOLO PARA LA PANTALLA PRINCIPAL  
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);fn_menu_1vez(fila, pag0, size_pag0);
            
            //LCD_I2C_CGRAM_WriteChar(0, 19, BACK);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            //LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }     
    }else if(menu_pag1_1 == 1){       
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);fn_menu_1vez(fila, pag1_1, size_pag1_1);          
            
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(3, 19, BACK);     
        }       
    }else if(menu_pag1_2 == 1){       
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);fn_menu_1vez(fila, pag1_2, size_pag1_2);
            
            LCD_I2C_CGRAM_WriteChar(0, 19, BACK);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            //LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }          
    }else if(menu_pag1_1_2_11 == 1 ||
             menu_pag1_1_2_21 == 1 ||
             menu_pag1_1_2_31 == 1 ){//TODO CONFIGURAR LAVADOS
        
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);fn_menu_1vez(fila, pag1_2_2_11, size_pag1_2_2_11);
   
            if(menu_pag1_1_2_11 == 1)      {LCD_I2C_WriteText(0,7,"CONFIG1");               
            }else if(menu_pag1_1_2_21 == 1){LCD_I2C_WriteText(0,7,"CONFIG2");
            }else if(menu_pag1_1_2_31 == 1){LCD_I2C_WriteText(0,7,"LAVADOG");
            }
            
            LCD_I2C_CGRAM_WriteChar(0, 19, BACK);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }
        if(pos>=4 && pos<=7){
            LCD_I2C_CGRAM_WriteChar(pos-4, 0, SELECT);fn_menu_1vez(fila, pag1_2_2_12, size_pag1_2_2_12);
            
            LCD_I2C_CGRAM_WriteChar(0, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            //LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }           
    }else if(menu_pag1_1_2_11_1 == 1 || 
             menu_pag1_1_2_11_2 == 1 ||
             menu_pag1_1_2_11_3 == 1 ||
             menu_pag1_1_2_11_4 == 1 ||
             menu_pag1_1_2_11_5 == 1 ||
             menu_pag1_1_2_11_6 == 1 ||
            
             menu_pag1_1_2_21_1 == 1 ||
             menu_pag1_1_2_21_2 == 1 ||
             menu_pag1_1_2_21_3 == 1 ||
             menu_pag1_1_2_21_4 == 1 ||
             menu_pag1_1_2_21_5 == 1 ||
             menu_pag1_1_2_21_6 == 1 ||
            
             menu_pag1_1_2_31_1 == 1 ||
             menu_pag1_1_2_31_2 == 1 ||
             menu_pag1_1_2_31_3 == 1 ||
             menu_pag1_1_2_31_4 == 1 ||
             menu_pag1_1_2_31_5 == 1 ||
             menu_pag1_1_2_31_6 == 1 ){//TODO CONFIG1,CONFIG2,LAVADOG
        
             
        
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT);fn_menu_1vez(fila, pag1_2_2_11_1, size_pag1_2_2_11_1);
            
            if(menu_pag1_1_2_11_1 == 1)      {LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"PRELAVADO:");               
            }else if(menu_pag1_1_2_11_2 == 1){LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"LAVADO   :"); 
            }else if(menu_pag1_1_2_11_3 == 1){LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"ENGUAJE 1:");
            }else if(menu_pag1_1_2_11_4 == 1){LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"ENGUAJE 2:");
            }else if(menu_pag1_1_2_11_5 == 1){LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"ENGUAJE 3:");
            }else if(menu_pag1_1_2_11_6 == 1){LCD_I2C_WriteText(0,7,"CONFIG1     ");LCD_I2C_WriteText(1,1,"EXPRIMIDO:");
            }
            
            if(menu_pag1_1_2_21_1 == 1)      {LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"PRELAVADO:");                
            }else if(menu_pag1_1_2_21_2 == 1){LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"LAVADO   :");  
            }else if(menu_pag1_1_2_21_3 == 1){LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"ENGUAJE 1:");
            }else if(menu_pag1_1_2_21_4 == 1){LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"ENGUAJE 2:");
            }else if(menu_pag1_1_2_21_5 == 1){LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"ENGUAJE 3:");
            }else if(menu_pag1_1_2_21_6 == 1){LCD_I2C_WriteText(0,7,"CONFIG2     ");LCD_I2C_WriteText(1,1,"EXPRIMIDO:");
            }
            
            if(menu_pag1_1_2_31_1 == 1)      {LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"PRELAVADO:");                
            }else if(menu_pag1_1_2_31_2 == 1){LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"LAVADO   :");  
            }else if(menu_pag1_1_2_31_3 == 1){LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"ENGUAJE 1:");
            }else if(menu_pag1_1_2_31_4 == 1){LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"ENGUAJE 2:");
            }else if(menu_pag1_1_2_31_5 == 1){LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"ENGUAJE 3:");
            }else if(menu_pag1_1_2_31_6 == 1){LCD_I2C_WriteText(0,7,"LAVADOG     ");LCD_I2C_WriteText(1,1,"EXPRIMIDO:");
            }
            
            LCD_I2C_CGRAM_WriteChar(0, 19, BACK);
            //LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            //LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            //LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }  
        if(pos>=4 && pos<=7){
            LCD_I2C_CGRAM_WriteChar(pos-4, 0, SELECT);fn_menu_1vez(fila, pag1_2_2_11_2, size_pag1_2_2_11_2);
        }
        
    }else{
        if(pos>=0 && pos<=3){
            LCD_I2C_CGRAM_WriteChar(0, 19, BACK);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }
        if(pos>=4 && pos<=7){
            LCD_I2C_CGRAM_WriteChar(0, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(1, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(2, 19, RIGTH);
            LCD_I2C_CGRAM_WriteChar(3, 19, RIGTH);      
        }        
    } 
    /*********************************************************************************************************************************/

    if(menu_pag1_2_1==1){
        if(pos>=0 && pos<=3){LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT)  ;fn_menu_1vez(fila, pag1_2_11, size_pag1_2_11);}
        if(pos>=4 && pos<=7){LCD_I2C_CGRAM_WriteChar(pos-4, 0, SELECT);fn_menu_1vez(fila, pag1_2_12, size_pag1_2_12);}
    }

    if(menu_pag1_1_2==1){
        if(pos>=0 && pos<=3){LCD_I2C_CGRAM_WriteChar(pos, 0, SELECT)  ;fn_menu_1vez(fila, pag1_2_21, size_pag1_2_21);}
        //if(pos>=4 && pos<=7){LCD_I2C_CGRAM_WriteChar(pos-4, 0, SELECT);fn_menu_1vez(fila, pag1_1_22, size_pag1_1_22);}
    }

  

    btnpress = false; 
}

uint8_t fnSwitch(uint8_t cant_Opc_Menu){
    uint8_t retorno = false;
    if(AVANCE){ 
        __delay_ms(150);
        fila++;
        if(fila >= cant_Opc_Menu) fila = cant_Opc_Menu - 1; 
        retorno = true;      
    }    
    
    if(menu_pag0 == 1){//SOLO PARA LA PANTALLA PRINCIPAL
        if(RETROCEDER){
            __delay_ms(150);
            fila--;
            if(fila<=1)fila=1; 
            retorno = true;
        }         
    }else if(menu_pag1_1 == 1){
        if(RETROCEDER){
            __delay_ms(150);
            fila--;
            if(fila<=2)fila=2; 
            retorno = true;
        } 
        
    }else{
        if(RETROCEDER){
            __delay_ms(150);
            fila--;
            if(fila<=0 || fila>=254)fila=0; 
            retorno = true;
        }         
    }   
    return retorno;
}

void IR_A_(uint8_t numFila, uint8_t *menu_salir, uint8_t *menu_entrar, char *menu[], uint8_t sizemenu, uint8_t filaAnterior){                 
    if(btnpress && fila==numFila){
        *menu_salir = SALIR;//0
        *menu_entrar = ENTRAR;
        fila=filaAnterior;
        fn_menu(fila, menu, sizemenu);
        btnpress = false;
    }
}

void LCD_ONOFF(uint8_t *flag_menus){
    switch(*flag_menus){
        case 0: LCD_I2C_WriteText(1,12,"OFF"); break;
        case 1: LCD_I2C_WriteText(1,12,"ON "); break;
        case 2: *flag_menus=0; break;
    }
}

void LCD_AGUA(uint8_t *flag_menus){
    switch(*flag_menus){
        case 0: LCD_I2C_WriteText(2,12,"FRIA    "); break;
        case 1: LCD_I2C_WriteText(2,12,"CALIENTE"); break;
        case 2: *flag_menus=0; break;
    }
}

void LCD_NIVEL(uint8_t *flag_menus){
    switch(*flag_menus){
        case 0: LCD_I2C_WriteText(3,12,"BAJO"); break;
        case 1: LCD_I2C_WriteText(3,12,"1/2 "); break;
        case 2: LCD_I2C_WriteText(3,12,"1/3 "); break;
        case 3: LCD_I2C_WriteText(3,12,"ALTO"); break;
        case 4: *flag_menus=0; break;
    }
}

void LCD_TIEMPO(uint8_t *flag_menus){
    switch(*flag_menus){
        case 0: LCD_I2C_WriteText(0,12,"30 min"); break;
        case 1: LCD_I2C_WriteText(0,12,"60 min"); break;
        case 2: LCD_I2C_WriteText(0,12,"90 min"); break;
        case 3: LCD_I2C_WriteText(0,12,"120min"); break;
        case 4: *flag_menus=0; break;
    } 
}
/**************************************************************************************************/
void LCD_MENU_CICLOS(char *menu_p1[]     , uint8_t sizem1 ,
                     char *menu_p2[]     , uint8_t sizem2 ,
                     uint8_t TIPO_LAVADO , uint8_t CICLO  ,          
                     uint8_t *flag_menu_1, uint8_t *onoff ,
                     uint8_t *flag_menu_2, uint8_t *agua  ,
                     uint8_t *flag_menu_3, uint8_t *nivel ,
                     uint8_t *flag_menu_4, uint8_t *tiempo){
    
    if(fila>=0 && fila<=3){
        if(fnSwitch(5)){ 
            fn_menu(fila, menu_p1, sizem1);
            
            eeprom_writex(TIPO_LAVADO*24 + CICLO*4+0,*onoff );
            eeprom_writex(TIPO_LAVADO*24 + CICLO*4+1,*agua  );
            eeprom_writex(TIPO_LAVADO*24 + CICLO*4+2,*nivel );
            eeprom_writex(TIPO_LAVADO*24 + CICLO*4+3,*tiempo);
        }
    }
    
    if(fila>=4 && fila<=7){if(fnSwitch(5)) fn_menu(fila, menu_p2, sizem2);}
    
    if(fila>=0 && fila<=3){
        /************** PRELAVADO: ON - OFF ***************/
        if((START_STOP==1 && fila==1) && *flag_menu_1==0){*flag_menu_1=1;}
        if((START_STOP==0 && fila==1) && *flag_menu_1==1){(*onoff)++;*flag_menu_1=0;}
        LCD_ONOFF(onoff);

        /************* AGUA: FRIA - CALIENTE **************/
        if((START_STOP==1 && fila==2) && *flag_menu_2==0){*flag_menu_2=1;}
        if((START_STOP==0 && fila==2) && *flag_menu_2==1){(*agua)++;*flag_menu_2=0;}
        LCD_AGUA(agua);

        /**************** NIVEL: 1/2 - 1/4 ****************/
        if((START_STOP==1 && fila==3) && *flag_menu_3==0){*flag_menu_3=1;}
        if((START_STOP==0 && fila==3) && *flag_menu_3==1){(*nivel)++;*flag_menu_3=0;}
        LCD_NIVEL(nivel);
    }
    if(fila>=4 && fila<=7){                              
        /**************** TIEMPO: 30min -  ****************/
        if((START_STOP==1 && fila==4) && *flag_menu_4==0){*flag_menu_4=1;}
        if((START_STOP==0 && fila==4) && *flag_menu_4==1){(*tiempo)++;*flag_menu_4=0;}
        LCD_TIEMPO(tiempo);                               
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

void __interrupt() interrupcion(){//cada 5ms

    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0H = 0x48;        //recargo el mismo valor: 55536
        TMR0L = 0xE5;
        //aqui entra el codigo 
        millis_count++;    
    }
}
uint32_t millis(void){
    return(millis_count); //retorna el valor del contador
}

uint8_t flag_1vez_tiempo=0;
uint32_t t1=0;

uint16_t temporizador(uint8_t row, uint8_t col, float tiempoTotalMinutos){
    static uint16_t tiempoTotalSegundos;
    static uint16_t hor,min,seg;
    
    //aqui el codigo  
    if(!flag_1vez_tiempo){
        tiempoTotalSegundos = (uint16_t)(tiempoTotalMinutos * 60);
        flag_1vez_tiempo=1;
    }
    
    LCD_I2C_WriteText(1,0,"  TIEMPO:");
    LCD_I2C_WriteText(1,17,"   ");

    if(hor<10){sprintf(buff,"0%1i",hor);LCD_I2C_WriteText(row,col,buff);}
    else      {sprintf(buff,":%2i",hor);LCD_I2C_WriteText(row,col,buff);}

    if(min<10){sprintf(buff,":0%1i",min);LCD_I2C_WriteText(row,col+2,buff);}
    else      {sprintf(buff,":%2i",min) ;LCD_I2C_WriteText(row,col+2,buff);}               

    if(seg<10){sprintf(buff,":0%1i",seg);LCD_I2C_WriteText(row,col+5,buff);}
    else      {sprintf(buff,":%2i",seg) ;LCD_I2C_WriteText(row,col+5,buff);} 

    if(millis() - t1 >= 1){
        hor  = (tiempoTotalSegundos/3600);
        min  = (tiempoTotalSegundos/60) % 60;
        seg  = (tiempoTotalSegundos % 60);               
        tiempoTotalSegundos--; 
        t1 = millis();            
    }
    return tiempoTotalSegundos+2;//le sumo 2 para corregir 
}

uint8_t sgte_ciclo=0;
uint8_t flag_GENERAL_PRELAVADO =0;
uint8_t flag_GENERAL_LAVADO    =0;
uint8_t flag_GENERAL_ENGUAJE1  =0;
uint8_t flag_GENERAL_ENGUAJE2  =0;
uint8_t flag_GENERAL_ENGUAJE3  =0;
uint8_t flag_GENERAL_EXPRIMIDO =0;

uint8_t flag_LAVADO1_PRELAVADO =0;

float tiempoLLenado=0.05;//2min   0.05=3seg  0.15=9seg
float tiempoDerIzq=0.1;//5min
float tiempoSoloDerecha=0.05;//3min
float tiempoExprimidoFinalCadaCiclo=0.05;

float tiempoCicloExprimido=0.05;
float tiempoParaAbrirTrancador=0.05;


void CICLO(uint8_t TIPO_CICLO, uint8_t TIPO_LAVADO[][4], uint16_t TIPO_NIVEL, float TIEMPO_CICLO_MIN){
    static uint8_t flag_tempo=0;
    static uint8_t flag_1vez_1=0;
    static uint8_t flag_1vez_2=0;
    static uint8_t flag_1vez_3=0;
    static uint8_t flag_1vez_4=0;
    static uint8_t flag_1vez_5=0;
    static uint8_t flag_1vez_6=0;
    static uint8_t flag_1vez_7=0;
    static uint8_t flag_delay1=0;
    static uint8_t flag_delay2=0;
    static uint8_t flag_abrirP=0;
    static uint8_t cant_Abiert=0;
    
    if(TIPO_CICLO != EXPRIMIDO){
        
        while(SEG_PUERTA == 0){ 
            
            
            flag_1vez_1=0;

            if(antes_prelavado==1) flag_1vez_2=1;
            else                   flag_1vez_2=0;

            if(flag_tempo==1) flag_1vez_2=1;
            else              flag_1vez_2=0;  

            flag_1vez_6=0;
            
            flag_delay1=0;
            
            if(!flag_abrirP){
                cant_Abiert++;
                flag_abrirP=1;
            }

            R_DESAGUE   = ABRIR;
            R_TRANCADOR = ABRIR;

            R_A_CALIENTE= OFF;
            R_A_FRIA    = OFF;

            R_IZQUIERDA = OFF;
            R_DERECHA   = OFF;

            R_EXPRIMIR = ABRIR;
            R_CONT_CICLOS = OFF;
            
            LCD_I2C_WriteText(0,0,"                    ");
            LCD_I2C_WriteText(1,0,"  CIERRE LA PUERTA  ");
            LCD_I2C_WriteText(2,0,"      POR FAVOR     ");
            //LCD_I2C_WriteText(3,0,"                    ");
            
            sprintf(buff,"VECES ABIERTAS: %1i   ",cant_Abiert);LCD_I2C_WriteText(3,0,buff);
            
            if(cant_Abiert==2){//cantidad de veces de abrir puerta para dar error
                LCD_I2C_ClearText();
                LCD_I2C_WriteText(0,0,"ERROR PUERTA");

                R_DESAGUE   = 0;
                R_TRANCADOR = 0; 
                R_A_CALIENTE= 0;
                R_A_FRIA    = 0;

                BUZZER  = ON;
                while(1);    
            }
        }

        while(SEG_PUERTA == 1 && sgte_ciclo==0){
            
            flag_abrirP=0;
            
            if(!flag_delay1){
                LCD_I2C_ClearText();
                LCD_I2C_WriteText(0,0,"                    ");
                LCD_I2C_WriteText(1,0,"  INCIANDO...       ");
                LCD_I2C_WriteText(2,0,"                    ");
                LCD_I2C_WriteText(3,0,"                    ");
                __delay_ms(1500);
            }

            flag_delay1=1;
            

            if(!flag_1vez_1){//hacer esto solo 1 vez

                switch(TIPO_CICLO){
                    case PRELAVADO: LCD_I2C_WriteText(0,0,"PRELAVADO: LLENANDO ");break;
                    case LAVADO   : LCD_I2C_WriteText(0,0,"LAVADO   : LLENANDO ");break;
                    case ENGUAJE1 : LCD_I2C_WriteText(0,0,"ENGUAJE1 : LLENANDO ");break;
                    case ENGUAJE2 : LCD_I2C_WriteText(0,0,"ENGUAJE2 : LLENANDO ");break;
                    case ENGUAJE3 : LCD_I2C_WriteText(0,0,"ENGUAJE3 : LLENANDO ");break;
                }

                switch(TIPO_NIVEL){
                    case 0: TIPO_NIVEL = NIVEL_BAJO;break;
                    case 1: TIPO_NIVEL = NIVEL_50  ;break;
                    case 2: TIPO_NIVEL = NIVEL_75  ;break;
                    case 3: TIPO_NIVEL = NIVEL_ALTO;break;
                }
                sprintf(buff,"%4i",TIPO_NIVEL);
                LCD_I2C_WriteText(0,16,buff);

                if(antes_prelavado==1 || antes_prelavado==2){
                    R_DESAGUE = ABRIR;
                }else{
                    R_DESAGUE = CERRAR;
                }

                R_TRANCADOR = CERRAR; 

                flag_1vez_1=1;
            }

            if(!flag_1vez_2){
                if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=1;LCD_I2C_WriteText(2,0,"%CALIENTE:ON ");}
                else                                {R_A_FRIA    =1;LCD_I2C_WriteText(2,0,"%FRIA    :ON ");}
                flag_1vez_2=1;          
            }

            //INICIAL EL CICLO CORRESPONDIENTE 
            while(antes_prelavado==0 && SEG_PUERTA==1){
                _PRSOST_FREQ = ADC_Read(0);sprintf(buff," N:%4i",_PRSOST_FREQ);LCD_I2C_WriteText(2,13,buff);
                _TERMOST_RES = ADC_Read(1);sprintf(buff,"TA:%4i",_TERMOST_RES);LCD_I2C_WriteText(3,0,buff);LCD_I2C_WriteText(3,7," PS:CERRADA  ");

                if(flag_tempo==0){//variable para hacer esto solo 1 vez o algo asi, TIEMPO DE LLENADO hasta la mitad                               
                    if(temporizador(1,9,tiempoLLenado)==0){//si pasan 2 min y el nivel esta por debajo de NIVEL_MITAD_BAJO
                        //AQUI EL PARAMETRO ES "NIVEL_BAJO"
                        if(_PRSOST_FREQ < TIPO_NIVEL/2){
                            //error, activar buzzer, apagar todo
                            LCD_I2C_ClearText();
                            LCD_I2C_WriteText(0,0,"ERROR 1");
                            
                            R_DESAGUE   = 0;
                            R_TRANCADOR = 0; 
                            R_A_CALIENTE= 0;
                            R_A_FRIA    = 0;
                            
                            BUZZER  = ON;
                            while(1);
                        }
                        flag_tempo=1;
                    }

                }else{//si mientras no llega a cero el temporizador  y el nivel pasa NIVEL_MITAD_BAJO,empieza EL CICLO:PRELAVADO,LAV,ENG,ETC
                    if(_PRSOST_FREQ >= TIPO_NIVEL/2){

                        switch(TIPO_CICLO){
                            case PRELAVADO: LCD_I2C_WriteText(0,0,"PRELAVADO: DER  IZQ ");break;
                            case LAVADO   : LCD_I2C_WriteText(0,0,"LAVADO   : DER  IZQ ");break;
                            case ENGUAJE1 : LCD_I2C_WriteText(0,0,"ENGUAJE1 : DER  IZQ ");break;
                            case ENGUAJE2 : LCD_I2C_WriteText(0,0,"ENGUAJE2 : DER  IZQ ");break;
                            case ENGUAJE3 : LCD_I2C_WriteText(0,0,"ENGUAJE3 : DER  IZQ ");break;
                        }

                        if(!flag_1vez_3){flag_1vez_tiempo=0;t1=0;flag_1vez_3=1;}//resetear el tiempo en pantalla 00:00:00
                        if(millis()-t2>=1){
                            tiempo_recurrido++;
                            contador_giro++;
                            contador_ciclos++;
                            if(TIPO_CICLO == LAVADO){contador_lavado_1min++;}
                            if(TIPO_CICLO == ENGUAJE3){contador_enguaje3_1min++;}
                            t2=millis();
                        } 
                        
                        //RELE CONTADOR DE CICLOS
                        if(contador_ciclos == 3){R_CONT_CICLOS = ON ;}//a 1min de empezar
                        if(contador_ciclos == 4){R_CONT_CICLOS = OFF;}//enciende 2seg = 5 - 3

                        if(TIPO_CICLO == LAVADO){
                            if(contador_lavado_1min == 1){R_DETERGENTE = ON ;}//60 a 1min encnder por 3 seg
                            if(contador_lavado_1min == 2){R_DETERGENTE = OFF;}//63
                        }

                        if(TIPO_CICLO == ENGUAJE3){
                            if(contador_enguaje3_1min == 1){R_ENJUAGE = ON ;}//60 a 1min encnder por 3 seg
                            if(contador_enguaje3_1min == 2){R_ENJUAGE = OFF;}//63
                        }

                        if(contador_giro==1) {R_DERECHA   = ON;}                                
                        if(contador_giro==4) {R_DERECHA   = OFF;}                             
                        if(contador_giro==9) {R_IZQUIERDA = ON;} 
                        if(contador_giro==12){R_IZQUIERDA = OFF;}
                        if(contador_giro==17){contador_giro=1;}

                        if(_PRSOST_FREQ >= TIPO_NIVEL){//el supera el nivel por defecto que colocamos
                            //apago la entrada de agua
                            if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=0;LCD_I2C_WriteText(2,0,"%CALIENTE:OFF");}
                            else                                {R_A_FRIA    =0;LCD_I2C_WriteText(2,0,"%FRIA    :OFF");}

                        }else{
                            if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=1;LCD_I2C_WriteText(2,0,"%CALIENTE:ON ");}
                            else                                {R_A_FRIA    =1;LCD_I2C_WriteText(2,0,"%FRIA    :ON ");}
                        }
                        //5min=300, TIEMPO DE GIRO DER IZQ
                        if(temporizador(1,9,TIEMPO_CICLO_MIN)==0){
                            contador_ciclos=0;tiempo_recurrido=0;t2=0;__delay_ms(3000);LCD_I2C_ClearText();antes_prelavado=1;}
                    }//end if(_PRSOST_FREQ >= NIVEL_MITAD_BAJO)
                }//end if(temporizador(2,1,2)==115)                           
            }//end while(antes_prelavado==0){

            while(antes_prelavado==1 && SEG_PUERTA==1){//DRENAMOS EL AGUA
                //__delay__ms(3000);//agregar este delay para evitar la inercia

                switch(TIPO_CICLO){//SOLO DERECHA 3MIN
                    case PRELAVADO: LCD_I2C_WriteText(0,0,"PRELAVADO: DER      ");break;
                    case LAVADO   : LCD_I2C_WriteText(0,0,"LAVADO   : DER      ");break;
                    case ENGUAJE1 : LCD_I2C_WriteText(0,0,"ENGUAJE1 : DER      ");break;
                    case ENGUAJE2 : LCD_I2C_WriteText(0,0,"ENGUAJE2 : DER      ");break;
                    case ENGUAJE3 : LCD_I2C_WriteText(0,0,"ENGUAJE3 : DER      ");break;
                }

                R_DESAGUE   = ABRIR;
                R_IZQUIERDA = OFF;
                R_DERECHA   = ON;
                
                _PRSOST_FREQ = ADC_Read(0);sprintf(buff," N:%4i",_PRSOST_FREQ);LCD_I2C_WriteText(2,13,buff);
                _TERMOST_RES = ADC_Read(1);sprintf(buff,"TA:%4i",_TERMOST_RES);LCD_I2C_WriteText(3,0,buff);LCD_I2C_WriteText(3,7," PS:CERRADA  ");
                if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=0;LCD_I2C_WriteText(2,0,"%CALIENTE:OFF");}
                else                                {R_A_FRIA    =0;LCD_I2C_WriteText(2,0,"%FRIA    :OFF");}

                if(!flag_1vez_4){flag_1vez_tiempo=0;t1=0;flag_1vez_4=1;}//resetear el tiempo en pantalla 00:00:00
                if(millis()-t2>=1){tiempo_recurrido++;t2=millis();}

                //3min=3  6seg=0.1 ///////////////////////////// aqui cambiar a 3min
                if(temporizador(1,9,tiempoSoloDerecha)==0){//espera que termine los 3min 
                    if(_PRSOST_FREQ < NIVEL_VACIO){//pregunta si se vaceo totalmente el agua
                        R_DERECHA  = OFF;
                        tiempo_recurrido=0;
                        t2=0;
                        LCD_I2C_ClearText();
                        antes_prelavado=2;
                    }else{//si no se vaceo, da error_2
                        //ERROR_2  
                        LCD_I2C_ClearText();
                        LCD_I2C_WriteText(0,0,"ERROR 2");
                        R_DESAGUE   = 0;
                        R_TRANCADOR = 0; 
                        R_A_CALIENTE= 0;
                        R_A_FRIA    = 0;
                        R_DERECHA   = OFF;

                        BUZZER  = ON;
                        while(1);
                    }//end if(_PRSOST_FREQ < 10)
                }

                if(_PRSOST_FREQ < NIVEL_VACIO){
                    R_DERECHA  = OFF;
                    tiempo_recurrido=0;
                    t2=0;
                    LCD_I2C_ClearText();

                    switch(TIPO_CICLO){//SOLO DERECHA 3MIN
                        case PRELAVADO: LCD_I2C_WriteText(0,0,"PRELAVADO: EXPRIMIDO");break;
                        case LAVADO   : LCD_I2C_WriteText(0,0,"LAVADO   : EXPRIMIDO");break;
                        case ENGUAJE1 : LCD_I2C_WriteText(0,0,"ENGUAJE1 : EXPRIMIDO");break;
                        case ENGUAJE2 : LCD_I2C_WriteText(0,0,"ENGUAJE2 : EXPRIMIDO");break;
                        case ENGUAJE3 : LCD_I2C_WriteText(0,0,"ENGUAJE3 : EXPRIMIDO");break;
                    }
                    antes_prelavado=2;
                } 
            }//end while(antes_prelavado==1)

            while(antes_prelavado==2 && SEG_PUERTA==1){//EXPRIMIDO FINAL DE CADA CICLO
                R_EXPRIMIR = CERRAR;
                
                switch(TIPO_CICLO){//SOLO DERECHA 3MIN
                    case PRELAVADO: LCD_I2C_WriteText(0,0,"PRELAVADO: EXPRIMIDO");break;
                    case LAVADO   : LCD_I2C_WriteText(0,0,"LAVADO   : EXPRIMIDO");break;
                    case ENGUAJE1 : LCD_I2C_WriteText(0,0,"ENGUAJE1 : EXPRIMIDO");break;
                    case ENGUAJE2 : LCD_I2C_WriteText(0,0,"ENGUAJE2 : EXPRIMIDO");break;
                    case ENGUAJE3 : LCD_I2C_WriteText(0,0,"ENGUAJE3 : EXPRIMIDO");break;
                }
                
                _PRSOST_FREQ = ADC_Read(0);sprintf(buff," N:%4i",_PRSOST_FREQ);LCD_I2C_WriteText(2,13,buff);
                _TERMOST_RES = ADC_Read(1);sprintf(buff,"TA:%4i",_TERMOST_RES);LCD_I2C_WriteText(3,0,buff);LCD_I2C_WriteText(3,7," PS:CERRADA  ");
                if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=0;LCD_I2C_WriteText(2,0,"%CALIENTE:OFF");}
                else                                {R_A_FRIA    =0;LCD_I2C_WriteText(2,0,"%FRIA    :OFF");}

                if(!flag_1vez_5){flag_1vez_tiempo=0;t1=0;flag_1vez_5=1;}//resetear el tiempo en pantalla 00:00:00
                if(millis()-t2>=1){tiempo_recurrido++;t2=millis();} 

                //2min=120   0.2*60=12seg 0.1=3seg 0.05=3seg
                if(temporizador(1,9,tiempoExprimidoFinalCadaCiclo)==0){

                    R_EXPRIMIR = ABRIR;
                    tiempo_recurrido=0;
                    t2=0;

                    //AQUI APAGAR TODO LO Q SE DEBA
                    LCD_I2C_ClearText();
                    LCD_I2C_WriteText(0,0,"  PASANDO A SGENTE  ");
                    __delay_ms(1000);

                    sgte_ciclo=1;
                    //flags para hacer solo una vez cada siclo
                    switch(TIPO_CICLO){//SOLO DERECHA 3MIN
                        case PRELAVADO: flag_GENERAL_PRELAVADO=1;break;
                        case LAVADO   : flag_GENERAL_LAVADO   =1;break;
                        case ENGUAJE1 : flag_GENERAL_ENGUAJE1 =1;break;
                        case ENGUAJE2 : flag_GENERAL_ENGUAJE2 =1;break;
                        case ENGUAJE3 : flag_GENERAL_ENGUAJE3 =1;break;
                    }
                    //reinicio todas las variables que hacen una funcion 1 vez
                    flag_tempo =0;
                    flag_1vez_1=0;
                    flag_1vez_2=0;
                    flag_1vez_3=0;
                    flag_1vez_4=0;
                    flag_1vez_5=0;
                    flag_1vez_tiempo=0;  
                    
                    flag_delay1=0;
                    flag_delay2=0;
                    //reinicio esta variable q controlar cada ciclo de los lavados,llenado, ciclo, girar ambos lados, exprimir
                    antes_prelavado=0;
                }
            }//end while(antes_prelavado==2)      
        }//end while(SEG_PUERTA == 1 && sgte_ciclo==0)
    }else{//CICLO EXPRIMIDO
        
        while(SEG_PUERTA == 0){ 

            R_DESAGUE   = ABRIR;
            R_TRANCADOR = ABRIR;

            R_A_CALIENTE= OFF;
            R_A_FRIA    = OFF;

            R_IZQUIERDA = OFF;
            R_DERECHA   = OFF;

            R_EXPRIMIR = ABRIR;
            LCD_I2C_WriteText(0,0,"                    ");
            LCD_I2C_WriteText(1,0,"  CIERRE LA PUERTA  ");
            LCD_I2C_WriteText(2,0,"      POR FAVOR     ");
            LCD_I2C_WriteText(3,0,"                    ");
        }
        
        
        
        while(SEG_PUERTA == 1 && sgte_ciclo==0){
        
            LCD_I2C_WriteText(0,0,"EXPRIMIDO: EXPRIMIDO");
            if(!flag_1vez_7) R_EXPRIMIR  = CERRAR; 
            
            R_TRANCADOR = CERRAR;

            _PRSOST_FREQ = ADC_Read(0);sprintf(buff," N:%4i",_PRSOST_FREQ);LCD_I2C_WriteText(2,13,buff);
            _TERMOST_RES = ADC_Read(1);sprintf(buff,"TA:%4i",_TERMOST_RES);LCD_I2C_WriteText(3,0,buff);LCD_I2C_WriteText(3,7," PS:CERRADA  ");
            if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=0;LCD_I2C_WriteText(2,0,"%CALIENTE:OFF");}
            else                                {R_A_FRIA    =0;LCD_I2C_WriteText(2,0,"%FRIA    :OFF");}

            if(!flag_1vez_5){flag_1vez_tiempo=0;t1=0;flag_1vez_5=1;}//resetear el tiempo en pantalla 00:00:00
            if(millis()-t2>=1){tiempo_recurrido++;t2=millis();} 

            if(temporizador(1,9,tiempoCicloExprimido)==0){//10min mas
                R_EXPRIMIR  = ABRIR;flag_1vez_7=1;
                LCD_I2C_WriteText(0,0," TERMINO EL LAVADO  ");
                flag_trancador=1;
                __delay_ms(1000);   
                LCD_I2C_ClearText();       
            }//end if(temporizador(1,9,tiempoCicloExprimido)==0) 

            while(flag_trancador==1 && SEG_PUERTA==1){//ESPERAR 3MIN DESPUES DE TERMINAR TODO PARA ABRIR TRANCADOR

                LCD_I2C_WriteText(0,0,"LIBERANDO TRANCADOR ");

                _PRSOST_FREQ = ADC_Read(0);sprintf(buff," N:%4i",_PRSOST_FREQ);LCD_I2C_WriteText(2,13,buff);
                _TERMOST_RES = ADC_Read(1);sprintf(buff,"TA:%4i",_TERMOST_RES);LCD_I2C_WriteText(3,0,buff);LCD_I2C_WriteText(3,7," PS:CERRADA  ");
                if(TIPO_LAVADO[TIPO_CICLO][AGUA]==1){R_A_CALIENTE=0;LCD_I2C_WriteText(2,0,"%CALIENTE:OFF");}
                else                                {R_A_FRIA    =0;LCD_I2C_WriteText(2,0,"%FRIA    :OFF");}

                if(!flag_1vez_6){flag_1vez_tiempo=0;t1=0;flag_1vez_6=1;}//resetear el tiempo en pantalla 00:00:00
                if(millis()-t2>=1){tiempo_recurrido++;t2=millis();} 

                if(temporizador(1,9,tiempoParaAbrirTrancador)==0){//3min mas
                    R_TRANCADOR = ABRIR;
                    LCD_I2C_ClearText();
                    LCD_I2C_WriteText(0,0,"FIN LAVADO COMPLETO!");
                    LCD_I2C_WriteText(1,0," TRANCADOR CERRADO  ");
                    LCD_I2C_WriteText(2,0,"PUEDE ABRIR LA PUERT");

                    while(SEG_PUERTA==1){
                        BUZZER = ON;
                    }
                        
                    BUZZER = OFF;
                    LCD_I2C_ClearText();
                    LCD_I2C_WriteText(0,0,"   PUERTA ABIERTA   ");
                    LCD_I2C_WriteText(1,0,"     GRACIAS!!!     ");
                    LCD_I2C_WriteText(2,0,"PRESIONE RESET PARA ");
                    LCD_I2C_WriteText(3,0,"COMENZAR OTRO LAVADO");

                    sgte_ciclo=1;
                    flag_GENERAL_EXPRIMIDO=1; 
                    flag_trancador=0; 
                    flag_1vez_7=0;
                }//end if(temporizador(1,9,tiempoParaAbrirTrancador)==0)
            }//end while(flag_trancador==1 && SEG_PUERTA==1)
        }//end while(SEG_PUERTA == 1 && sgte_ciclo==0){
        
    }//end if(TIPO_CICLO != EXPRIMIDO)
}

void REFRESH_CONFIG1(void){
    _CONFIG1[PRELAVADO][ONOFF] =PREL_pag1_1_2_11_1;
    _CONFIG1[PRELAVADO][AGUA]  =AGUA_pag1_1_2_11_2;
    _CONFIG1[PRELAVADO][NIVEL] =NIVE_pag1_1_2_11_3;
    _CONFIG1[PRELAVADO][TIEMPO]=TIEM_pag1_1_2_11_4;

    _CONFIG1[LAVADO][ONOFF]    =PREL_pag1_1_2_12_1;
    _CONFIG1[LAVADO][AGUA]     =AGUA_pag1_1_2_12_2;
    _CONFIG1[LAVADO][NIVEL]    =NIVE_pag1_1_2_12_3;
    _CONFIG1[LAVADO][TIEMPO]   =TIEM_pag1_1_2_12_4;

    _CONFIG1[ENGUAJE1][ONOFF]  =PREL_pag1_1_2_13_1;
    _CONFIG1[ENGUAJE1][AGUA]   =AGUA_pag1_1_2_13_2;
    _CONFIG1[ENGUAJE1][NIVEL]  =NIVE_pag1_1_2_13_3;
    _CONFIG1[ENGUAJE1][TIEMPO] =TIEM_pag1_1_2_13_4;

    _CONFIG1[ENGUAJE2][ONOFF]  =PREL_pag1_1_2_14_1;
    _CONFIG1[ENGUAJE2][AGUA]   =AGUA_pag1_1_2_14_2;
    _CONFIG1[ENGUAJE2][NIVEL]  =NIVE_pag1_1_2_14_3;
    _CONFIG1[ENGUAJE2][TIEMPO] =TIEM_pag1_1_2_14_4;

    _CONFIG1[ENGUAJE3][ONOFF]  =PREL_pag1_1_2_15_1;
    _CONFIG1[ENGUAJE3][AGUA]   =AGUA_pag1_1_2_15_2;
    _CONFIG1[ENGUAJE3][NIVEL]  =NIVE_pag1_1_2_15_3;
    _CONFIG1[ENGUAJE3][TIEMPO] =TIEM_pag1_1_2_15_4;

    _CONFIG1[EXPRIMIDO][ONOFF] =PREL_pag1_1_2_16_1;
    _CONFIG1[EXPRIMIDO][AGUA]  =AGUA_pag1_1_2_16_2;
    _CONFIG1[EXPRIMIDO][NIVEL] =NIVE_pag1_1_2_16_3;
    _CONFIG1[EXPRIMIDO][TIEMPO]=TIEM_pag1_1_2_16_4;
}

void REFRESH_CONFIG2(void){   
    _CONFIG2[PRELAVADO][ONOFF] =PREL_pag1_1_2_21_1;
    _CONFIG2[PRELAVADO][AGUA]  =AGUA_pag1_1_2_21_2;
    _CONFIG2[PRELAVADO][NIVEL] =NIVE_pag1_1_2_21_3;
    _CONFIG2[PRELAVADO][TIEMPO]=TIEM_pag1_1_2_21_4;

    _CONFIG2[LAVADO][ONOFF]    =PREL_pag1_1_2_22_1;
    _CONFIG2[LAVADO][AGUA]     =AGUA_pag1_1_2_22_2;
    _CONFIG2[LAVADO][NIVEL]    =NIVE_pag1_1_2_22_3;
    _CONFIG2[LAVADO][TIEMPO]   =TIEM_pag1_1_2_22_4;

    _CONFIG2[ENGUAJE1][ONOFF]  =PREL_pag1_1_2_23_1;
    _CONFIG2[ENGUAJE1][AGUA]   =AGUA_pag1_1_2_23_2;
    _CONFIG2[ENGUAJE1][NIVEL]  =NIVE_pag1_1_2_23_3;
    _CONFIG2[ENGUAJE1][TIEMPO] =TIEM_pag1_1_2_23_4;

    _CONFIG2[ENGUAJE2][ONOFF]  =PREL_pag1_1_2_24_1;
    _CONFIG2[ENGUAJE2][AGUA]   =AGUA_pag1_1_2_24_2;
    _CONFIG2[ENGUAJE2][NIVEL]  =NIVE_pag1_1_2_24_3;
    _CONFIG2[ENGUAJE2][TIEMPO] =TIEM_pag1_1_2_24_4;

    _CONFIG2[ENGUAJE3][ONOFF]  =PREL_pag1_1_2_25_1;
    _CONFIG2[ENGUAJE3][AGUA]   =AGUA_pag1_1_2_25_2;
    _CONFIG2[ENGUAJE3][NIVEL]  =NIVE_pag1_1_2_25_3;
    _CONFIG2[ENGUAJE3][TIEMPO] =TIEM_pag1_1_2_25_4;

    _CONFIG2[EXPRIMIDO][ONOFF] =PREL_pag1_1_2_26_1;
    _CONFIG2[EXPRIMIDO][AGUA]  =AGUA_pag1_1_2_26_2;
    _CONFIG2[EXPRIMIDO][NIVEL] =NIVE_pag1_1_2_26_3;
    _CONFIG2[EXPRIMIDO][TIEMPO]=TIEM_pag1_1_2_26_4;   
}

void REFRESH_LAVADOG(void){
    _LAVADOG[PRELAVADO][ONOFF] =PREL_pag1_1_2_31_1;
    _LAVADOG[PRELAVADO][AGUA]  =AGUA_pag1_1_2_31_2;
    _LAVADOG[PRELAVADO][NIVEL] =NIVE_pag1_1_2_31_3;
    _LAVADOG[PRELAVADO][TIEMPO]=TIEM_pag1_1_2_31_4;

    _LAVADOG[LAVADO][ONOFF]    =PREL_pag1_1_2_32_1;
    _LAVADOG[LAVADO][AGUA]     =AGUA_pag1_1_2_32_2;
    _LAVADOG[LAVADO][NIVEL]    =NIVE_pag1_1_2_32_3;
    _LAVADOG[LAVADO][TIEMPO]   =TIEM_pag1_1_2_32_4;

    _LAVADOG[ENGUAJE1][ONOFF]  =PREL_pag1_1_2_33_1;
    _LAVADOG[ENGUAJE1][AGUA]   =AGUA_pag1_1_2_33_2;
    _LAVADOG[ENGUAJE1][NIVEL]  =NIVE_pag1_1_2_33_3;
    _LAVADOG[ENGUAJE1][TIEMPO] =TIEM_pag1_1_2_33_4;

    _LAVADOG[ENGUAJE2][ONOFF]  =PREL_pag1_1_2_34_1;
    _LAVADOG[ENGUAJE2][AGUA]   =AGUA_pag1_1_2_34_2;
    _LAVADOG[ENGUAJE2][NIVEL]  =NIVE_pag1_1_2_34_3;
    _LAVADOG[ENGUAJE2][TIEMPO] =TIEM_pag1_1_2_34_4;

    _LAVADOG[ENGUAJE3][ONOFF]  =PREL_pag1_1_2_35_1;
    _LAVADOG[ENGUAJE3][AGUA]   =AGUA_pag1_1_2_35_2;
    _LAVADOG[ENGUAJE3][NIVEL]  =NIVE_pag1_1_2_35_3;
    _LAVADOG[ENGUAJE3][TIEMPO] =TIEM_pag1_1_2_35_4;

    _LAVADOG[EXPRIMIDO][ONOFF] =PREL_pag1_1_2_36_1;
    _LAVADOG[EXPRIMIDO][AGUA]  =AGUA_pag1_1_2_36_2;
    _LAVADOG[EXPRIMIDO][NIVEL] =NIVE_pag1_1_2_36_3;
    _LAVADOG[EXPRIMIDO][TIEMPO]=TIEM_pag1_1_2_36_4;   
}

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    //OSCCON = 0x72;    //oscilador interno a 8MHz
      
    TRISA = 255;//todo PORTA como entrada 
    TRISB = 0;  //todo PORTB como salida
    TRISC = 0;  //todo PORTC como salida
    TRISD = 0;  //todo PORTD como salida
    TRISE = 255;//todo PORTE como entrada

    LATA = 0;//todos los puertos inicia apagados
    LATB = 0;
    LATC = 0;
    LATD = 0;
    LATE = 0;

    //En el programa de PICKIT3 desmarcar la casilla ENABLE (EEPROM DATA) de la parte inferior izquierda
    //Subir solo la primera vez y luego mantener este codigo comentado
    //for(uint8_t i=0; i<=200; i++) eeprom_writex(i,1);
    

    /******************* READ EEPROM *************************/
    
    /*********************** EEPROM - CONFIG1 *********************************/
    //CONFIG1 - CICLO PRELAVADO 
    PREL_pag1_1_2_11_1=eeprom_readx(CONFIG1*24 + PRELAVADO*4+0);
    AGUA_pag1_1_2_11_2=eeprom_readx(CONFIG1*24 + PRELAVADO*4+1);
    NIVE_pag1_1_2_11_3=eeprom_readx(CONFIG1*24 + PRELAVADO*4+2);
    TIEM_pag1_1_2_11_4=eeprom_readx(CONFIG1*24 + PRELAVADO*4+3);
    //CONFIG1 - CICLO LAVADO 
    PREL_pag1_1_2_12_1=eeprom_readx(CONFIG1*24 + LAVADO*4+0);
    AGUA_pag1_1_2_12_2=eeprom_readx(CONFIG1*24 + LAVADO*4+1);
    NIVE_pag1_1_2_12_3=eeprom_readx(CONFIG1*24 + LAVADO*4+2);
    TIEM_pag1_1_2_12_4=eeprom_readx(CONFIG1*24 + LAVADO*4+3); 
    //CONFIG1 - CICLO ENGUAJE1
    PREL_pag1_1_2_13_1=eeprom_readx(CONFIG1*24 + ENGUAJE1*4+0);
    AGUA_pag1_1_2_13_2=eeprom_readx(CONFIG1*24 + ENGUAJE1*4+1);
    NIVE_pag1_1_2_13_3=eeprom_readx(CONFIG1*24 + ENGUAJE1*4+2);
    TIEM_pag1_1_2_13_4=eeprom_readx(CONFIG1*24 + ENGUAJE1*4+3);
    //CONFIG1 - CICLO ENGUAJE2
    PREL_pag1_1_2_14_1=eeprom_readx(CONFIG1*24 + ENGUAJE2*4+0);
    AGUA_pag1_1_2_14_2=eeprom_readx(CONFIG1*24 + ENGUAJE2*4+1);
    NIVE_pag1_1_2_14_3=eeprom_readx(CONFIG1*24 + ENGUAJE2*4+2);
    TIEM_pag1_1_2_14_4=eeprom_readx(CONFIG1*24 + ENGUAJE2*4+3);
    //CONFIG1 - CICLO ENGUAJE3
    PREL_pag1_1_2_15_1=eeprom_readx(CONFIG1*24 + ENGUAJE3*4+0);
    AGUA_pag1_1_2_15_2=eeprom_readx(CONFIG1*24 + ENGUAJE3*4+1);
    NIVE_pag1_1_2_15_3=eeprom_readx(CONFIG1*24 + ENGUAJE3*4+2);
    TIEM_pag1_1_2_15_4=eeprom_readx(CONFIG1*24 + ENGUAJE3*4+3);
    //CONFIG1 - CICLO EXPRIMIDO
    PREL_pag1_1_2_16_1=eeprom_readx(CONFIG1*24 + EXPRIMIDO*4+0);
    AGUA_pag1_1_2_16_2=eeprom_readx(CONFIG1*24 + EXPRIMIDO*4+1);
    NIVE_pag1_1_2_16_3=eeprom_readx(CONFIG1*24 + EXPRIMIDO*4+2);
    TIEM_pag1_1_2_16_4=eeprom_readx(CONFIG1*24 + EXPRIMIDO*4+3);
        /*********************************************************/
        REFRESH_CONFIG1();
    
    /*********************** EEPROM - CONFIG2 *********************************/
    //CONFIG2 - CICLO PRELAVADO 
    PREL_pag1_1_2_21_1=eeprom_readx(CONFIG2*24 + PRELAVADO*4+0);
    AGUA_pag1_1_2_21_2=eeprom_readx(CONFIG2*24 + PRELAVADO*4+1);
    NIVE_pag1_1_2_21_3=eeprom_readx(CONFIG2*24 + PRELAVADO*4+2);
    TIEM_pag1_1_2_21_4=eeprom_readx(CONFIG2*24 + PRELAVADO*4+3);
    //CONFIG2 - CICLO LAVADO 
    PREL_pag1_1_2_22_1=eeprom_readx(CONFIG2*24 + LAVADO*4+0);
    AGUA_pag1_1_2_22_2=eeprom_readx(CONFIG2*24 + LAVADO*4+1);
    NIVE_pag1_1_2_22_3=eeprom_readx(CONFIG2*24 + LAVADO*4+2);
    TIEM_pag1_1_2_22_4=eeprom_readx(CONFIG2*24 + LAVADO*4+3); 
    //CONFIG2 - CICLO ENGUAJE1
    PREL_pag1_1_2_23_1=eeprom_readx(CONFIG2*24 + ENGUAJE1*4+0);
    AGUA_pag1_1_2_23_2=eeprom_readx(CONFIG2*24 + ENGUAJE1*4+1);
    NIVE_pag1_1_2_23_3=eeprom_readx(CONFIG2*24 + ENGUAJE1*4+2);
    TIEM_pag1_1_2_23_4=eeprom_readx(CONFIG2*24 + ENGUAJE1*4+3);
    //CONFIG2 - CICLO ENGUAJE2
    PREL_pag1_1_2_24_1=eeprom_readx(CONFIG2*24 + ENGUAJE2*4+0);
    AGUA_pag1_1_2_24_2=eeprom_readx(CONFIG2*24 + ENGUAJE2*4+1);
    NIVE_pag1_1_2_24_3=eeprom_readx(CONFIG2*24 + ENGUAJE2*4+2);
    TIEM_pag1_1_2_24_4=eeprom_readx(CONFIG2*24 + ENGUAJE2*4+3);
    //CONFIG2 - CICLO ENGUAJE3
    PREL_pag1_1_2_25_1=eeprom_readx(CONFIG2*24 + ENGUAJE3*4+0);
    AGUA_pag1_1_2_25_2=eeprom_readx(CONFIG2*24 + ENGUAJE3*4+1);
    NIVE_pag1_1_2_25_3=eeprom_readx(CONFIG2*24 + ENGUAJE3*4+2);
    TIEM_pag1_1_2_25_4=eeprom_readx(CONFIG2*24 + ENGUAJE3*4+3);
    //CONFIG2 - CICLO EXPRIMIDO
    PREL_pag1_1_2_26_1=eeprom_readx(CONFIG2*24 + EXPRIMIDO*4+0);
    AGUA_pag1_1_2_26_2=eeprom_readx(CONFIG2*24 + EXPRIMIDO*4+1);
    NIVE_pag1_1_2_26_3=eeprom_readx(CONFIG2*24 + EXPRIMIDO*4+2);
    TIEM_pag1_1_2_26_4=eeprom_readx(CONFIG2*24 + EXPRIMIDO*4+3);
        /*********************************************************/
        REFRESH_CONFIG2();

    /*********************** EEPROM - LAVADOG *********************************/
    //LAVADOG - CICLO PRELAVADO 
    //LAVADOG[PRELAVADO][ONOFF]=eeprom_readx(LAVADOG*24 + PRELAVADO*4+0);
    PREL_pag1_1_2_31_1=eeprom_readx(LAVADOG*24 + PRELAVADO*4+0);
    AGUA_pag1_1_2_31_2=eeprom_readx(LAVADOG*24 + PRELAVADO*4+1);
    NIVE_pag1_1_2_31_3=eeprom_readx(LAVADOG*24 + PRELAVADO*4+2);
    TIEM_pag1_1_2_31_4=eeprom_readx(LAVADOG*24 + PRELAVADO*4+3);
    //LAVADOG - CICLO LAVADO 
    PREL_pag1_1_2_32_1=eeprom_readx(LAVADOG*24 + LAVADO*4+0);
    AGUA_pag1_1_2_32_2=eeprom_readx(LAVADOG*24 + LAVADO*4+1);
    NIVE_pag1_1_2_32_3=eeprom_readx(LAVADOG*24 + LAVADO*4+2);
    TIEM_pag1_1_2_32_4=eeprom_readx(LAVADOG*24 + LAVADO*4+3); 
    //LAVADOG - CICLO ENGUAJE1
    PREL_pag1_1_2_33_1=eeprom_readx(LAVADOG*24 + ENGUAJE1*4+0);
    AGUA_pag1_1_2_33_2=eeprom_readx(LAVADOG*24 + ENGUAJE1*4+1);
    NIVE_pag1_1_2_33_3=eeprom_readx(LAVADOG*24 + ENGUAJE1*4+2);
    TIEM_pag1_1_2_33_4=eeprom_readx(LAVADOG*24 + ENGUAJE1*4+3);
    //LAVADOG - CICLO ENGUAJE2
    PREL_pag1_1_2_34_1=eeprom_readx(LAVADOG*24 + ENGUAJE2*4+0);
    AGUA_pag1_1_2_34_2=eeprom_readx(LAVADOG*24 + ENGUAJE2*4+1);
    NIVE_pag1_1_2_34_3=eeprom_readx(LAVADOG*24 + ENGUAJE2*4+2);
    TIEM_pag1_1_2_34_4=eeprom_readx(LAVADOG*24 + ENGUAJE2*4+3);
    //LAVADOG - CICLO ENGUAJE3
    PREL_pag1_1_2_35_1=eeprom_readx(LAVADOG*24 + ENGUAJE3*4+0);
    AGUA_pag1_1_2_35_2=eeprom_readx(LAVADOG*24 + ENGUAJE3*4+1);
    NIVE_pag1_1_2_35_3=eeprom_readx(LAVADOG*24 + ENGUAJE3*4+2);
    TIEM_pag1_1_2_35_4=eeprom_readx(LAVADOG*24 + ENGUAJE3*4+3);
    //LAVADOG - CICLO EXPRIMIDO
    PREL_pag1_1_2_36_1=eeprom_readx(LAVADOG*24 + EXPRIMIDO*4+0);
    AGUA_pag1_1_2_36_2=eeprom_readx(LAVADOG*24 + EXPRIMIDO*4+1);
    NIVE_pag1_1_2_36_3=eeprom_readx(LAVADOG*24 + EXPRIMIDO*4+2);
    TIEM_pag1_1_2_36_4=eeprom_readx(LAVADOG*24 + EXPRIMIDO*4+3);
    /*********************************************************/
        REFRESH_LAVADOG();
    
    TMR0_Init();
    ADC_Init(TAD_8,FOSC_4,AN0_AN1_ANALOG);
  
    LCD_I2C_Init(); 
    LCD_I2C_CGRAM_CreateChar(0, ch_Back);
    LCD_I2C_CGRAM_CreateChar(1, ch_Select);
    LCD_I2C_CGRAM_CreateChar(2, ch_Right);
    print_Initial_Message();
    //__delay_ms(500);
    LCD_I2C_ClearText();

    fila=1;
    fn_menu_1vez(fila, pag0, size_pag0);
    

    while(1){
        selectOption();
        
        /**************************** MENU_PAG0 *******************************/
         if(menu_pag0 == 1){   
            if(fila>=0 && fila<=3){if(fnSwitch(3)){ fn_menu(fila, pag0, size_pag0);}}
            /********************* IR A "LAVADO GENERAL" **********************/
            //Atras(1, &menu_pag0, &menu_pag1_1, pag1_1, size_pag1_1, 0);
            /******************* IR A "LAVADO GENERAL" **********************/
            IR_A_(OPCN1, &menu_pag0, &menu_pag1_1, pag1_1, size_pag1_1, 2);
            /******************* IR A "MENU DE OPCIONES" **********************/
            IR_A_(OPCN2, &menu_pag0, &menu_pag1_2, pag1_2, size_pag1_2, 0);
        }//end if(menu_pag0 == 1)
        
            /******************** LAVADO GENERAL ******************************/   
            if(menu_pag1_1 == 1){
                if(fila>=0 && fila<=3){if(fnSwitch(4)){ fn_menu(fila, pag1_1, size_pag1_1);}}
                /******************* ATRAS - IR A "OPCN_NO" *******************/
                IR_A_(OPCN_NO, &menu_pag1_1, &menu_pag0, pag0, size_pag0, 1);
                 /********************* IR A "OPCN_SI" ************************/
                IR_A_(OPCN_SI, &menu_pag1_1, &menu_pag1_1_1, pag_Llenado, size_pag_Llenado, 1);

                
                
                
            }//end if(menu_pag1_1 == 1)
                /************************ OPCN SI **********************************/
                if(menu_pag1_1_1 == 1){ 
                    
                    REFRESH_LAVADOG();

                    while(_LAVADOG[PRELAVADO][ONOFF]==ON && flag_GENERAL_PRELAVADO==0){ 
                        CICLO(PRELAVADO, _LAVADOG, _LAVADOG[PRELAVADO][NIVEL], tiempoDerIzq);                       
                    }
                    
                    sgte_ciclo=0;
                    
                    while(_LAVADOG[LAVADO][ONOFF]   ==ON && flag_GENERAL_LAVADO   ==0){
                        CICLO(LAVADO   , _LAVADOG, _LAVADOG[LAVADO][NIVEL]   , tiempoDerIzq);
                    }
                    
                    sgte_ciclo=0;
                    
                    while(_LAVADOG[ENGUAJE1][ONOFF]   ==ON && flag_GENERAL_ENGUAJE1==0){
                        CICLO(ENGUAJE1   , _LAVADOG, _LAVADOG[ENGUAJE1][NIVEL]   , tiempoDerIzq);
                    }
                    
                    sgte_ciclo=0;
                    
                    while(_LAVADOG[ENGUAJE2][ONOFF]   ==ON && flag_GENERAL_ENGUAJE2==0){
                        CICLO(ENGUAJE2   , _LAVADOG, _LAVADOG[ENGUAJE2][NIVEL]   , tiempoDerIzq);
                    }
                    
                    sgte_ciclo=0;
                    
                    while(_LAVADOG[ENGUAJE3][ONOFF]   ==ON && flag_GENERAL_ENGUAJE3==0){
                        CICLO(ENGUAJE3   , _LAVADOG, _LAVADOG[ENGUAJE3][NIVEL]   , tiempoDerIzq);
                    }
                    
                    sgte_ciclo=0;
                    
                    while(_LAVADOG[EXPRIMIDO][ONOFF]   ==ON && flag_GENERAL_EXPRIMIDO==0){
                        CICLO(EXPRIMIDO   , _LAVADOG, _LAVADOG[EXPRIMIDO][NIVEL]   , tiempoDerIzq);
                    }
                    
                }//end if(menu_pag1_1_1 == 1)

            /*********************** MENU DE OPCIONES *************************/           
            if(menu_pag1_2 == 1){
                //sprintf(buff,"d:%i",fila);LCD_I2C_WriteText(0,8,buff);          
                if(fila>=0 && fila<=3){if(fnSwitch(3)){ fn_menu(fila, pag1_2, size_pag1_2);}}
                /************************** ATRAS *****************************/
                IR_A_(ATRAS, &menu_pag1_2, &menu_pag0, pag0, size_pag0, 2);          
                /************ IR A "SELECCIONAR LAVADO" ***********************/
                IR_A_(OPCN1, &menu_pag1_2, &menu_pag1_2_1, pag1_2_11, size_pag1_2_11, 0);
                /************ IR A "CONFIGURAR LAVADOS" ***********************/
                IR_A_(OPCN2, &menu_pag1_2, &menu_pag1_1_2, pag1_2_11, size_pag1_2_11, 0);
            }//end if(menu_pag1_2 == 1)
        
                /*******************  "SELECCIONAR LAVADO" ********************/ 
                if(menu_pag1_2_1 == 1){
                    if(fila>=0 && fila<=3){if(fnSwitch(8)) fn_menu(fila, pag1_2_11, size_pag1_2_11);}
                    if(fila>=4 && fila<=7){if(fnSwitch(8)) fn_menu(fila, pag1_2_12, size_pag1_2_12);}   
                    /************************** ATRAS *************************/
                    IR_A_(ATRAS, &menu_pag1_2_1, &menu_pag1_2, pag1_2, size_pag1_2, 1);
                    /***************** IR A LAVADOS 1 *******************/
                    IR_A_(OPCN1, &menu_pag1_2_1, &menu_pag1_1_1_1, pag1_2, size_pag1_2, 0);
                }//end if(menu_pag1_1_1 == 1)
        
                    /********************* LAVADOS 1 **************************/
                    if(menu_pag1_1_1_1 == 1){
                        //CICLO(PRELAVADO, _LAVADO1, NIVEL_50, 2);

                        while(_LAVADO1[PRELAVADO][ONOFF]==ON && flag_LAVADO1_PRELAVADO==0){ 
                            CICLO(PRELAVADO, _LAVADO1, _LAVADO1[PRELAVADO][NIVEL], 2);                       
                        }

                        sgte_ciclo=0;
                        
                        
                        /********************* ATRAS  *************************/
                        //IR_A_(ATRAS, &menu_pag1_1_1_1, &menu_pag1_2_1, pag1_2_11, size_pag1_2_11, 0);
                    }//end if(menu_pag1_1_1_1 == 1)
        
                /******************* "CONFIGURAR LAVADOS" *********************/
                if(menu_pag1_1_2 == 1){

                    if(fila>=0 && fila<=3){if(fnSwitch(4)) fn_menu(fila, pag1_2_21, size_pag1_2_21);}  
                    //if(fila>=4 && fila<=7){if(fnSwitch(8)) fn_menu(fila, pag1_1_22, size_pag1_1_22);}  

                    /************************ ATRAS  **************************/
                    IR_A_(ATRAS, &menu_pag1_1_2, &menu_pag1_2, pag1_2, size_pag1_2, 2);
                    /************************ IR A CONFIG1  *******************/                
                    IR_A_(OPCN1, &menu_pag1_1_2, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 0);
                    /************************ IR A CONFIG2  *******************/
                    IR_A_(OPCN2, &menu_pag1_1_2, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 0);
                    /************************ IR A CONFIG2  *******************/
                    IR_A_(OPCN3, &menu_pag1_1_2, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 0);
                    
                }//end if(menu_pag1_1_2 == 1)
        
                    /********************** "CONFIG 1" ************************/
                    if(menu_pag1_1_2_11 == 1){

                        if(fila>=0 && fila<=3){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_11, size_pag1_2_2_11);} 
                        if(fila>=4 && fila<=7){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_12, size_pag1_2_2_12);} 
                        
                        if(fila>=0 && fila<=3){
                            //_CONFIG1[PRELAVADO][ONOFF]=PREL_pag1_1_2_11_1;
                            if(PREL_pag1_1_2_11_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_CONFIG1[LAVADO][ONOFF]   =PREL_pag1_1_2_12_1;
                            if(PREL_pag1_1_2_12_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}
                            //_CONFIG1[ENGUAJE1][ONOFF] =PREL_pag1_1_2_13_1;
                            if(PREL_pag1_1_2_13_1 == 1){LCD_I2C_WriteText(3,15,"ON ");}else{LCD_I2C_WriteText(3,15,"OFF");}
                        }
                        
                        if(fila>=4 && fila<=7){
                            //_CONFIG1[ENGUAJE2][ONOFF] =PREL_pag1_1_2_14_1;
                            if(PREL_pag1_1_2_14_1 == 1){LCD_I2C_WriteText(0,15,"ON ");}else{LCD_I2C_WriteText(0,15,"OFF");}
                            //_CONFIG1[ENGUAJE3][ONOFF] =PREL_pag1_1_2_15_1;
                            if(PREL_pag1_1_2_15_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_CONFIG1[EXPRIMIDO][ONOFF]=PREL_pag1_1_2_16_1;
                            if(PREL_pag1_1_2_16_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}
                                                    
                        }
                        
                        /************************ ATRAS ***********************/
                        IR_A_(ATRAS, &menu_pag1_1_2_11, &menu_pag1_1_2, pag1_2_11, size_pag1_2_11, 1);
                        /*************** IR A "CICLO PRELAVADO" ***************/
                        IR_A_(OPCN1, &menu_pag1_1_2_11, &menu_pag1_1_2_11_1, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO LAVADO" *****************/
                        IR_A_(OPCN2, &menu_pag1_1_2_11, &menu_pag1_1_2_11_2, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN3, &menu_pag1_1_2_11, &menu_pag1_1_2_11_3, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN4, &menu_pag1_1_2_11, &menu_pag1_1_2_11_4, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN5, &menu_pag1_1_2_11, &menu_pag1_1_2_11_5, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN6, &menu_pag1_1_2_11, &menu_pag1_1_2_11_6, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                    }//end if(menu_pag1_1_2_61 == 1)
        
                        /*************** CONFIG1: CICLO PRELAVADO  *************/
                        if(menu_pag1_1_2_11_1 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,           PRELAVADO,
                                            &flag_pag1_1_2_11_1, &PREL_pag1_1_2_11_1, 
                                            &flag_pag1_1_2_11_2, &AGUA_pag1_1_2_11_2,
                                            &flag_pag1_1_2_11_3, &NIVE_pag1_1_2_11_3,
                                            &flag_pag1_1_2_11_4, &TIEM_pag1_1_2_11_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_1, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 1);    
                        }//end if(menu_pag1_1_2_11_1 == 1)
        
                        /*************** CONFIG1: CICLO LAVADO ****************/
                        if(menu_pag1_1_2_11_2 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,              LAVADO,
                                            &flag_pag1_1_2_12_1, &PREL_pag1_1_2_12_1, 
                                            &flag_pag1_1_2_12_2, &AGUA_pag1_1_2_12_2,
                                            &flag_pag1_1_2_12_3, &NIVE_pag1_1_2_12_3,
                                            &flag_pag1_1_2_12_4, &TIEM_pag1_1_2_12_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_2, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 2);    
                        }//end if(menu_pag1_1_2_11_2 == 1)
        
                        /*************** CONFIG1: CICLO ENGUAJ1 ***************/
                        if(menu_pag1_1_2_11_3 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,            ENGUAJE1,
                                            &flag_pag1_1_2_13_1, &PREL_pag1_1_2_13_1, 
                                            &flag_pag1_1_2_13_2, &AGUA_pag1_1_2_13_2,
                                            &flag_pag1_1_2_13_3, &NIVE_pag1_1_2_13_3,
                                            &flag_pag1_1_2_13_4, &TIEM_pag1_1_2_13_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_3, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 3);    
                        }//end if(menu_pag1_1_2_11_3 == 1)
        
                        /*************** CONFIG1: CICLO ENGUAJ2 ***************/
                        if(menu_pag1_1_2_11_4 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,            ENGUAJE2,
                                            &flag_pag1_1_2_14_1, &PREL_pag1_1_2_14_1, 
                                            &flag_pag1_1_2_14_2, &AGUA_pag1_1_2_14_2,
                                            &flag_pag1_1_2_14_3, &NIVE_pag1_1_2_14_3,
                                            &flag_pag1_1_2_14_4, &TIEM_pag1_1_2_14_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_4, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 4);    
                        }//end if(menu_pag1_1_2_11_4 == 1)
        
                        /*************** CONFIG1: CICLO ENGUAJ3 ***************/
                        if(menu_pag1_1_2_11_5 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,            ENGUAJE3,
                                            &flag_pag1_1_2_15_1, &PREL_pag1_1_2_15_1, 
                                            &flag_pag1_1_2_15_2, &AGUA_pag1_1_2_15_2,
                                            &flag_pag1_1_2_15_3, &NIVE_pag1_1_2_15_3,
                                            &flag_pag1_1_2_15_4, &TIEM_pag1_1_2_15_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_5, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 5);    
                        }//end if(menu_pag1_1_2_11_5 == 1)
        
                        /*************** CONFIG1: CICLO EXPRIMIDO *************/
                        if(menu_pag1_1_2_11_6 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG1            ,           EXPRIMIDO,
                                            &flag_pag1_1_2_16_1, &PREL_pag1_1_2_16_1, 
                                            &flag_pag1_1_2_16_2, &AGUA_pag1_1_2_16_2,
                                            &flag_pag1_1_2_16_3, &NIVE_pag1_1_2_16_3,
                                            &flag_pag1_1_2_16_4, &TIEM_pag1_1_2_16_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_11_6, &menu_pag1_1_2_11, pag1_2_2_11, size_pag1_2_2_11, 6);    
                        }//end if(menu_pag1_1_2_11_6 == 1)
        
        
        
        
        
        
        
        
        
        
                    /********************** "CONFIG 2" ************************/
                    if(menu_pag1_1_2_21 == 1){

                        if(fila>=0 && fila<=3){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_11, size_pag1_2_2_11);} 
                        if(fila>=4 && fila<=7){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_12, size_pag1_2_2_12);} 
                        
                        if(fila>=0 && fila<=3){
                            //_CONFIG2[PRELAVADO][ONOFF]=PREL_pag1_1_2_21_1;
                            if(PREL_pag1_1_2_21_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_CONFIG2[LAVADO][ONOFF]   =PREL_pag1_1_2_22_1;
                            if(PREL_pag1_1_2_22_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}
                            //_CONFIG2[ENGUAJE1][ONOFF] =PREL_pag1_1_2_23_1;
                            if(PREL_pag1_1_2_23_1 == 1){LCD_I2C_WriteText(3,15,"ON ");}else{LCD_I2C_WriteText(3,15,"OFF");}
                        }
                        
                        if(fila>=4 && fila<=7){
                            //_CONFIG2[ENGUAJE2][ONOFF] =PREL_pag1_1_2_24_1;
                            if(PREL_pag1_1_2_24_1 == 1){LCD_I2C_WriteText(0,15,"ON ");}else{LCD_I2C_WriteText(0,15,"OFF");}
                            //_CONFIG2[ENGUAJE3][ONOFF] =PREL_pag1_1_2_25_1;
                            if(PREL_pag1_1_2_25_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_CONFIG2[EXPRIMIDO][ONOFF]=PREL_pag1_1_2_26_1;
                            if(PREL_pag1_1_2_26_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}                              
                        }
                        
                        /************************ ATRAS ***********************/
                        IR_A_(ATRAS, &menu_pag1_1_2_21, &menu_pag1_1_2, pag1_2_11, size_pag1_2_11, 2);
                        /*************** IR A "CICLO PRELAVADO" ***************/
                        IR_A_(OPCN1, &menu_pag1_1_2_21, &menu_pag1_1_2_21_1, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO LAVADO" *****************/
                        IR_A_(OPCN2, &menu_pag1_1_2_21, &menu_pag1_1_2_21_2, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN3, &menu_pag1_1_2_21, &menu_pag1_1_2_21_3, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN4, &menu_pag1_1_2_21, &menu_pag1_1_2_21_4, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN5, &menu_pag1_1_2_21, &menu_pag1_1_2_21_5, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN6, &menu_pag1_1_2_21, &menu_pag1_1_2_21_6, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                    }//end if(menu_pag1_1_2_21 == 1)
        
                        /*************** CONFIG2: CICLO PRELAVADO  *************/
                        if(menu_pag1_1_2_21_1 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,           PRELAVADO,
                                            &flag_pag1_1_2_21_1, &PREL_pag1_1_2_21_1, 
                                            &flag_pag1_1_2_21_2, &AGUA_pag1_1_2_21_2,
                                            &flag_pag1_1_2_21_3, &NIVE_pag1_1_2_21_3,
                                            &flag_pag1_1_2_21_4, &TIEM_pag1_1_2_21_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_1, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 1);    
                        }//end if(menu_pag1_1_2_21_1 == 1)
        
                        /*************** CONFIG2: CICLO LAVADO ****************/
                        if(menu_pag1_1_2_21_2 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,              LAVADO,
                                            &flag_pag1_1_2_22_1, &PREL_pag1_1_2_22_1, 
                                            &flag_pag1_1_2_22_2, &AGUA_pag1_1_2_22_2,
                                            &flag_pag1_1_2_22_3, &NIVE_pag1_1_2_22_3,
                                            &flag_pag1_1_2_22_4, &TIEM_pag1_1_2_22_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_2, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 2);    
                        }//end if(menu_pag1_1_2_21_2 == 1)
        
                        /*************** CONFIG2: CICLO ENGUAJ1 ***************/
                        if(menu_pag1_1_2_21_3 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,            ENGUAJE1,
                                            &flag_pag1_1_2_23_1, &PREL_pag1_1_2_23_1, 
                                            &flag_pag1_1_2_23_2, &AGUA_pag1_1_2_23_2,
                                            &flag_pag1_1_2_23_3, &NIVE_pag1_1_2_23_3,
                                            &flag_pag1_1_2_23_4, &TIEM_pag1_1_2_23_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_3, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 3);    
                        }//end if(menu_pag1_1_2_21_3 == 1)
        
                        /*************** CONFIG2: CICLO ENGUAJ2 ***************/
                        if(menu_pag1_1_2_21_4 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,            ENGUAJE2,
                                            &flag_pag1_1_2_24_1, &PREL_pag1_1_2_24_1, 
                                            &flag_pag1_1_2_24_2, &AGUA_pag1_1_2_24_2,
                                            &flag_pag1_1_2_24_3, &NIVE_pag1_1_2_24_3,
                                            &flag_pag1_1_2_24_4, &TIEM_pag1_1_2_24_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_4, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 4);    
                        }//end if(menu_pag1_1_2_21_4 == 1)
        
                        /*************** CONFIG2: CICLO ENGUAJ3 ***************/
                        if(menu_pag1_1_2_21_5 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,            ENGUAJE3,
                                            &flag_pag1_1_2_25_1, &PREL_pag1_1_2_25_1, 
                                            &flag_pag1_1_2_25_2, &AGUA_pag1_1_2_25_2,
                                            &flag_pag1_1_2_25_3, &NIVE_pag1_1_2_25_3,
                                            &flag_pag1_1_2_25_4, &TIEM_pag1_1_2_25_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_5, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 5);    
                        }//end if(menu_pag1_1_2_21_5 == 1)
        
                        /*************** CONFIG2: CICLO EXPRIMIDO *************/
                        if(menu_pag1_1_2_21_6 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            CONFIG2            ,           EXPRIMIDO,
                                            &flag_pag1_1_2_26_1, &PREL_pag1_1_2_26_1, 
                                            &flag_pag1_1_2_26_2, &AGUA_pag1_1_2_26_2,
                                            &flag_pag1_1_2_26_3, &NIVE_pag1_1_2_26_3,
                                            &flag_pag1_1_2_26_4, &TIEM_pag1_1_2_26_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_21_6, &menu_pag1_1_2_21, pag1_2_2_11, size_pag1_2_2_11, 6);    
                        }//end if(menu_pag1_1_2_21_6 == 1)
        
        
        
        
        
        
        
        
        
        
        
        
                    /********************** "LAVADO G" ************************/
                    if(menu_pag1_1_2_31 == 1){
                        
                        if(fila>=0 && fila<=3){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_11, size_pag1_2_2_11);} 
                        if(fila>=4 && fila<=7){if(fnSwitch(7)) fn_menu(fila, pag1_2_2_12, size_pag1_2_2_12);} 
                        
                        if(fila>=0 && fila<=3){
                            //_LAVADOG[PRELAVADO][ONOFF]=PREL_pag1_1_2_31_1;
                            if(PREL_pag1_1_2_31_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_LAVADOG[LAVADO][ONOFF]   =PREL_pag1_1_2_32_1;
                            if(PREL_pag1_1_2_32_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}
                            //_LAVADOG[ENGUAJE1][ONOFF] =PREL_pag1_1_2_33_1;
                            if(PREL_pag1_1_2_33_1 == 1){LCD_I2C_WriteText(3,15,"ON ");}else{LCD_I2C_WriteText(3,15,"OFF");}
                        }
                        
                        if(fila>=4 && fila<=7){
                            //_LAVADOG[ENGUAJE2][ONOFF] =PREL_pag1_1_2_34_1;
                            if(PREL_pag1_1_2_34_1 == 1){LCD_I2C_WriteText(0,15,"ON ");}else{LCD_I2C_WriteText(0,15,"OFF");}
                            //_LAVADOG[ENGUAJE3][ONOFF] =PREL_pag1_1_2_35_1;
                            if(PREL_pag1_1_2_35_1 == 1){LCD_I2C_WriteText(1,15,"ON ");}else{LCD_I2C_WriteText(1,15,"OFF");}
                            //_LAVADOG[EXPRIMIDO][ONOFF]=PREL_pag1_1_2_36_1;
                            if(PREL_pag1_1_2_36_1 == 1){LCD_I2C_WriteText(2,15,"ON ");}else{LCD_I2C_WriteText(2,15,"OFF");}                                                   
                        }
                        
                        /************************ ATRAS ***********************/
                        IR_A_(ATRAS, &menu_pag1_1_2_31, &menu_pag1_1_2, pag1_2_11, size_pag1_2_11, 3);
                        /*************** IR A "CICLO PRELAVADO" ***************/
                        IR_A_(OPCN1, &menu_pag1_1_2_31, &menu_pag1_1_2_31_1, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO LAVADO" *****************/
                        IR_A_(OPCN2, &menu_pag1_1_2_31, &menu_pag1_1_2_31_2, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN3, &menu_pag1_1_2_31, &menu_pag1_1_2_31_3, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN4, &menu_pag1_1_2_31, &menu_pag1_1_2_31_4, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN5, &menu_pag1_1_2_31, &menu_pag1_1_2_31_5, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                        /**************** IR A "CICLO ENGUAJE1" ***************/
                        IR_A_(OPCN6, &menu_pag1_1_2_31, &menu_pag1_1_2_31_6, pag1_2_2_11_1, size_pag1_2_2_11_1, 0);
                    }//end if(menu_pag1_1_2_21 == 1)
        
                        /*************** LAVADO G: CICLO PRELAVADO  *************/
                        if(menu_pag1_1_2_31_1 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,           PRELAVADO,
                                            &flag_pag1_1_2_31_1, &PREL_pag1_1_2_31_1, 
                                            &flag_pag1_1_2_31_2, &AGUA_pag1_1_2_31_2,
                                            &flag_pag1_1_2_31_3, &NIVE_pag1_1_2_31_3,
                                            &flag_pag1_1_2_31_4, &TIEM_pag1_1_2_31_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_1, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 1);    
                        }//end if(menu_pag1_1_2_31_1 == 1)
        
                        /*************** LAVADO G: CICLO LAVADO ****************/
                        if(menu_pag1_1_2_31_2 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,              LAVADO,
                                            &flag_pag1_1_2_32_1, &PREL_pag1_1_2_32_1, 
                                            &flag_pag1_1_2_32_2, &AGUA_pag1_1_2_32_2,
                                            &flag_pag1_1_2_32_3, &NIVE_pag1_1_2_32_3,
                                            &flag_pag1_1_2_32_4, &TIEM_pag1_1_2_32_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_2, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 2);    
                        }//end if(menu_pag1_1_2_31_2 == 1)
        
                        /*************** LAVADO G: CICLO ENGUAJ1 ***************/
                        if(menu_pag1_1_2_31_3 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,            ENGUAJE1,
                                            &flag_pag1_1_2_33_1, &PREL_pag1_1_2_33_1, 
                                            &flag_pag1_1_2_33_2, &AGUA_pag1_1_2_33_2,
                                            &flag_pag1_1_2_33_3, &NIVE_pag1_1_2_33_3,
                                            &flag_pag1_1_2_33_4, &TIEM_pag1_1_2_33_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_3, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 3);    
                        }//end if(menu_pag1_1_2_31_3 == 1)
        
                        /*************** LAVADO G: CICLO ENGUAJ2 ***************/
                        if(menu_pag1_1_2_31_4 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,            ENGUAJE2,
                                            &flag_pag1_1_2_34_1, &PREL_pag1_1_2_34_1, 
                                            &flag_pag1_1_2_34_2, &AGUA_pag1_1_2_34_2,
                                            &flag_pag1_1_2_34_3, &NIVE_pag1_1_2_34_3,
                                            &flag_pag1_1_2_34_4, &TIEM_pag1_1_2_34_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_4, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 4);    
                        }//end if(menu_pag1_1_2_31_4 == 1)
        
                        /*************** LAVADO G: CICLO ENGUAJ3 ***************/
                        if(menu_pag1_1_2_31_5 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,            ENGUAJE3,
                                            &flag_pag1_1_2_35_1, &PREL_pag1_1_2_35_1, 
                                            &flag_pag1_1_2_35_2, &AGUA_pag1_1_2_35_2,
                                            &flag_pag1_1_2_35_3, &NIVE_pag1_1_2_35_3,
                                            &flag_pag1_1_2_35_4, &TIEM_pag1_1_2_35_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_5, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 5);    
                        }//end if(menu_pag1_1_2_31_5 == 1)
        
                        /*************** LAVADO G: CICLO EXPRIMIDO *************/
                        if(menu_pag1_1_2_31_6 == 1){
                            LCD_MENU_CICLOS(pag1_2_2_11_1      , size_pag1_2_2_11_1,
                                            pag1_2_2_11_2      , size_pag1_2_2_11_2,
                                            LAVADOG            ,           EXPRIMIDO,
                                            &flag_pag1_1_2_36_1, &PREL_pag1_1_2_36_1, 
                                            &flag_pag1_1_2_36_2, &AGUA_pag1_1_2_36_2,
                                            &flag_pag1_1_2_36_3, &NIVE_pag1_1_2_36_3,
                                            &flag_pag1_1_2_36_4, &TIEM_pag1_1_2_36_4 );
                            /********************** ATRAS *********************/
                            IR_A_(ATRAS, &menu_pag1_1_2_31_6, &menu_pag1_1_2_31, pag1_2_2_11, size_pag1_2_2_11, 6);    
                        }//end if(menu_pag1_1_2_21_6 == 1)
                        
    }//end while(1)             
}//end void main