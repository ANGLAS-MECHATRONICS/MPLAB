#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "LCD_4_BIT.h"

void LCD_Send_Byte(uint8_t byte){  //escribir un BYTE     
    LCD_EN = 1;     //Habilito EN para leer o escribir
    __delay_us(20); 
    //movemos el nible mas alto
    LCD_DB4 = (byte & (1 << 4)) >> 4;
    LCD_DB5 = (byte & (1 << 5)) >> 5;
    LCD_DB6 = (byte & (1 << 6)) >> 6;
    LCD_DB7 = (byte & (1 << 7)) >> 7;
    __delay_us(20);
    LCD_EN = 0; //Desabilito EN 
    
    LCD_EN = 1;
    __delay_us(20);
    //movemos el nible mas bajo
    LCD_DB4 = (byte & (1 << 0)) >> 0;
    LCD_DB5 = (byte & (1 << 1)) >> 1;
    LCD_DB6 = (byte & (1 << 2)) >> 2;
    LCD_DB7 = (byte & (1 << 3)) >> 3;
    __delay_us(20);
    LCD_EN = 0;
}
//Enviar un byte de comando al controlador hitachi HD44780
void LCD_WriteCommand(uint8_t command){ 
  LCD_RS=0;
  LCD_Send_Byte(command);
}

//Enviar un byte de datos al controlador hitachi HD44780
void LCD_WriteData(uint8_t data){ 
  LCD_RS=1;
  LCD_Send_Byte(data);
}

void LCD_Init(){
    TRIS_LCD_RS   = PIN_OUT;
    TRIS_LCD_EN   = PIN_OUT;
    TRIS_LCD_DB4  = PIN_OUT;
    TRIS_LCD_DB5  = PIN_OUT;
    TRIS_LCD_DB6  = PIN_OUT;
    TRIS_LCD_DB7  = PIN_OUT;
     
    __delay_ms(100);                   // esperar un tiempo mayor  a 100ms para VDD estable
    LCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode
    __delay_ms(5);                     // esperar un tiempo >100uS
    LCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode otra vez segun datasheet
    __delay_ms(2);                     // esperar un tiempo >100uS
    LCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode otra vez segun datasheet
    __delay_ms(2);                     // esperar un tiempo >100uS
    
    LCD_WriteCommand(0b00100000);      // mando el valor que me indica en la incializacion
    __delay_ms(2);                     // esperar un tiempo >100uS
    
    LCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode otra vez segun datasheet
    __delay_ms(2);                     // esperar un tiempo >53uS
    
    LCD_WriteCommand(DISPLAY_ON);      // display control on, cursor off, blink off
    __delay_ms(2);                     // esperar un tiempo >53uS
    
    LCD_WriteCommand(DISPLAY_CLEAR);   // display control on, cursor off, blink off
    __delay_ms(5);                    // esperar un tiempo >3mS
    
    LCD_WriteCommand(ENTRY_MODE_SET);  // cursor se mueve hacia la derecha, el contador de direcciones DDRAM (AC) más 1
    __delay_ms(2);                     // esperar un tiempo >53mS
    //fin de la inicializacion
    
    LCD_WriteCommand(0b00001100);     // mando el valor que me indica en la incializacion
    __delay_ms(2);                    // esperar un tiempo >53mS
}

// Limpiar el texto de la pantalla
void LCD_ClearText(){
  LCD_WriteCommand(DISPLAY_CLEAR);
  __delay_ms(5);
}

//TEXTO
void LCD_WriteText(uint8_t row, uint8_t col, char* string){
    //row -> 0,1,2,3        col -> 0,1,2,3,4,5,6,7
    switch (row) {
        case 0: col = col + 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col = col + 0xC0;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col = col + 0x94;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col = col + 0xD4;break; // operacion para agregar ala fila 3 su columna "x"
        default:col = col + 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }

    LCD_WriteCommand(col);
    //Funcion para mandar strings sin saber el tamaño de la cadena
    //while(*string != '\0')
    while (*string)
        LCD_WriteData(*string++);
}
