 
#ifndef MAX7219_LIB_H
#define	MAX7219_LIB_H

#include <xc.h> // include processor files - each processor file is guarded.  

//mapa de direcciones del registro a utilizar
#define NO_OPERACION 0x00
#define DIGIT_0      0x01
#define DIGIT_1      0x02
#define DIGIT_2      0x03
#define DIGIT_3      0x04
#define DIGIT_4      0x05
#define DIGIT_5      0x06
#define DIGIT_6      0x07
#define DIGIT_7      0x08
#define DECODE_MODE  0x09
#define INTENSITY    0x0A
#define SCAN_LIMIT   0x0B
#define SHUTDOWN     0x0C
#define DISPLAY_TEST 0x0F

//Operaciones para SHUTDOWN
#define OFF    0x00 //SHUTDOWN_MODE
#define ON     0x01 //NORMAL_OPERATION_S

//Operaciones para DECODE_MODE
#define NO_DECODE    0x00
#define CODEB_0      0x01
#define CODEB_3      0x0F
#define CODEB_7      0xFF

//Operaciones para INTENSITY
#define DUTY_1_32    0x00
#define DUTY_3_32    0x01
#define DUTY_5_32    0x02
#define DUTY_7_32    0x03
#define DUTY_9_32    0x04
#define DUTY_11_32   0x05
#define DUTY_13_32   0x06
#define DUTY_15_32   0x07
#define DUTY_17_32   0x08
#define DUTY_19_32   0x09
#define DUTY_21_32   0x0A
#define DUTY_23_32   0x0B
#define DUTY_25_32   0x0C
#define DUTY_27_32   0x0D
#define DUTY_29_32   0x0E
#define DUTY_31_32   0x0F

//Operaciones para SCAN_LIMIT
#define SCAN_0    0x00
#define SCAN_1    0x01
#define SCAN_2    0x02
#define SCAN_3    0x03
#define SCAN_4    0x04
#define SCAN_5    0x05
#define SCAN_6    0x06
#define SCAN_7    0x07

//Operaciones para DISPLAY_TEST
#define NORMAL_OPERATION_D    0x00
#define TEST_MODE             0x01

//Definir las funciones a utilizar
void MAX7219_Init();
void MAX7219_Tx(char dir, char dato, char matrices); //mandar una dato
void MAX7219_No_Op(void);                            // mono no operacion
//void MATRIZ_ON(char nMatriz);
//void MATRIZ_OFF(char nMatriz);
void MAX7219_Clear_All(void);
void MATRIZ_Clear(char matriz);
void MATRIZ_Brillo(char nMatriz,char brillo);
void MATRIZ_Write(char nMatriz);
void MATRIZ_Write_End(char nMatriz);
void MATRIZ_Mandar(char dir,char dato,char nMatriz);
    
  
#endif	/* XC_HEADER_TEMPLATE_H */

