#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "LCD_I2C.h"
#include "I2C.h"

void PCF8574_Write(uint8_t byte){
    I2C_Start();
    I2C_Master_Wait();
    I2C_Master_Write(PCF8574_ADDRESS);
    I2C_Master_Wait();
    I2C_Master_Write(byte);
    I2C_Master_Wait();
    I2C_Stop();
    I2C_Master_Wait(); 
}

//Enviar un byte de comando al controlador hitachi HD44780
void LCD_I2C_WriteCommand(uint8_t command){ 
    uint8_t highnibble;
    uint8_t lownibble;
    
    highnibble = (command & 0xF0) | BACKLIGHT;
    lownibble  = (uint8_t)(((command & 0x0F)<<4)| BACKLIGHT);
    
    PCF8574_Write(highnibble | PIN_EN); //habilito EN 
    __delay_us(20);
    PCF8574_Write(highnibble); //deshabilito EN
    __delay_us(20);

    PCF8574_Write(lownibble | PIN_EN); //habilito EN 
    __delay_us(20);
    PCF8574_Write(lownibble); //deshabilito EN
    __delay_us(20);
}

//Enviar un byte de datos al controlador hitachi HD44780
void LCD_I2C_WriteData(uint8_t data){ 
    uint8_t highnibble;
    uint8_t lownibble;
    //backligth siempre activado
    highnibble = (data & 0xF0) | BACKLIGHT;
    lownibble  = (uint8_t)(((data & 0x0F)<<4)| BACKLIGHT);
    
    PCF8574_Write(highnibble | PIN_EN | PIN_RS); //habilito EN 
    __delay_us(20);
    PCF8574_Write(highnibble | PIN_RS); //deshabilito EN
    __delay_us(20);

  
    PCF8574_Write(lownibble | PIN_EN | PIN_RS); //habilito EN 
    __delay_us(20);
    PCF8574_Write(lownibble | PIN_RS); //deshabilito EN
    __delay_us(20);
}

void LCD_I2C_Init(void){ 
 
    I2C_Master_Init(100000);
    PCF8574_Write(0x00);//envio un cero para garantizar que todos los pines del PCF8574 inicien en LOW y asi no tener errores
    __delay_ms(100);
/*
 * La inicializacion del datasheet no funciona
 * Esta inicializacion la saque del siguiente blog de internet y funciona muy bien, y ahi lo explica
 * https://web.alfredstate.edu/faculty/weimandn/lcd/lcd_initialization/lcd_initialization_index.html  
*/ 
    
/*
 *MODE_4_BITS 
 *Recordar que para enviar un byte se hace de la siguiente manera: 
 *Primero se envia los 4 bits MSB con ENABLE=1,luego los mismos 4 bits MSB con ENABLE=0
 *Luego   se envia los 4 bits LSB con ENABLE=1,luego los mismos 4 bits LSB con ENABLE=0
 *  
 *Segun el blog los primeros 4 datos se deben enviar el dato en solo 4 bytes
 *  Ejemplo quiero enviar el dato 0xAB, con LCD_I2C_WriteCommand envia en 8 bytes de la siguiente manera: 0x27=PCF8574_ADDRESS
 *      0x27,0xA8, //ENABLE=1 
 *      0x27,0xAC, //ENABLE=0 
 *      0x27,0xB8, //ENABLE=1 
 *      0x27,0xBC, //ENABLE=0 
 *Por eso uso 2 veces PCF8574_Write ya que solo envia en 2 bytes y solo necesito enviar los 4 bits MSB y enviaria asi:
 *      1RA VEZ PCF8574_Write(0xA8): 0x27,0xA8, //ENABLE=1 
 *      2DA VEZ PCF8574_Write(0xAC): 0x27,0xAC, //ENABLE=0   
 *      ya no necesito enviar "B" porque es irrelevante segun el blog
 * 
 *Ahora al dato 0x3X y le añado 0C=0b00001100 porque BACKLIGHT(PIN K)=ON  ENABLE(PIN E)=ON  y tambien porque estamos controlando por I2C
 *Luego al dato 0x3X y le añado 08=0b00001000 porque BACKLIGHT(PIN K)=ON  ENABLE(PIN E)=OFF y tambien porque estamos controlando por I2C 
 */   
    PCF8574_Write(0x3C);PCF8574_Write(0x38);__delay_ms(5);//MODE_4_BITS    
    PCF8574_Write(0x3C);PCF8574_Write(0x38);__delay_ms(5);//MODE_4_BITS        
    PCF8574_Write(0x3C);PCF8574_Write(0x38);__delay_ms(5);//MODE_4_BITS       
    PCF8574_Write(0x2C);PCF8574_Write(0x28);__delay_ms(5);//FUNCTION_SET_1
    LCD_I2C_WriteCommand(FUNCTION_SET_2);__delay_ms(5);  
    LCD_I2C_WriteCommand(DISPLAY_ON_1)  ;__delay_ms(5);     
    LCD_I2C_WriteCommand(DISPLAY_CLEAR) ;__delay_ms(5);  
    LCD_I2C_WriteCommand(ENTRY_MODE_SET);__delay_ms(5); 
    LCD_I2C_WriteCommand(DISPLAY_ON_2)  ;__delay_ms(5);      
}

// Limpiar el texto de la pantalla
void LCD_I2C_ClearText(){
  LCD_I2C_WriteCommand(DISPLAY_CLEAR);
  __delay_ms(2);
}

//TEXTO
void LCD_I2C_WriteText(uint8_t row, uint8_t col, char* string){
    //row -> 0,1,2,3        col -> 0,1,2,3,4,5,6,7
    switch (row) {
        case 0: col = col + 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col = col + 0xC0;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col = col + 0x94;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col = col + 0xD4;break; // operacion para agregar ala fila 3 su columna "x"
        default:col = col + 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }

    LCD_I2C_WriteCommand(col);
    //Funcion para mandar strings sin saber el tamaño de la cadena
    //while(*string != '\0')
    while (*string)
        LCD_I2C_WriteData(*string++);
}

void LCD_I2C_CGRAM_CreateChar(uint8_t pos, const uint8_t *msg){
	//pos = pos - 1;//para empezar a enumarar desde el 1 y no desde 0
    if(pos < 8){//puedo usar maximo 8 caracteres especiales
    	LCD_I2C_WriteCommand(0x40 + (pos*8));
        for(unsigned char i=0; i<8; i++){
        	LCD_I2C_WriteData(msg[i]);
        }
    }
}

void LCD_I2C_CGRAM_WriteChar(uint8_t row, uint8_t col, uint8_t pos){
	//pos = pos - 1;//para empezar a enumarar desde el 1 y no desde 0
	//row = row - 1;//para empezar desde la fila    1 y no desde la fila    0
	//col = col - 1;//para empezar desde la columna 1 y no desde la columna 0
    
	//row -> 1,2,3,4        col -> 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20
    switch (row) {
        case 0: col = col + 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col = col + 0xC0;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col = col + 0x94;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col = col + 0xD4;break; // operacion para agregar ala fila 3 su columna "x"
        default:col = col + 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }
    LCD_I2C_WriteCommand(col);

	LCD_I2C_WriteData(pos);
}












