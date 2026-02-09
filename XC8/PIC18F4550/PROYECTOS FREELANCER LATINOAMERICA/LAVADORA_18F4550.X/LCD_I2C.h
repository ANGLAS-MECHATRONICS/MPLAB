#ifndef LCD_I2C_H
#define	LCD_I2C_H

// P7 P6 P5 P4 P3 P2 P1 P0 (PCF8574)
// D7 D6 D5 D4 K  E  RW RS (LCD16X2)         K es el BACKLIGHT 

// RS: REGISTER SELECT
// RS = 0 (IR:Instruccion Register) - Registro para configuracion de pantalla
// RS = 1 (DR:Data Register)        - Registro para acceder alas memorias RAM ROM

#define PCF8574_ADDRESS 0x4E //0b01001110
//#define PCF8574_ADDRESS 0x40 //0b01000000 

#define  PIN_RS    0x01
#define  PIN_RW    0x02
#define  PIN_EN    0x04
#define  BACKLIGHT 0x08

#define FUNCTION_SET_2 0x28
#define DISPLAY_ON_1   0x08
#define DISPLAY_CLEAR  0x01
#define ENTRY_MODE_SET 0x06
#define DISPLAY_ON_2   0x0C

// RS: REGISTER SELECT
// RS = 0 (IR:Instruccion Register) - Registro para configuracion de pantalla
// RS = 1 (DR:Data Register)        - Registro para acceder alas memorias RAM ROM

void PCF8574_Write(uint8_t byte);
void LCD_I2C_WriteData(uint8_t data);
void LCD_I2C_WriteCommand(uint8_t command);
void LCD_I2C_Init(void);
void LCD_I2C_ClearText(void);
void LCD_I2C_WriteText(uint8_t row, uint8_t col, char* string);

void LCD_I2C_CGRAM_CreateChar(uint8_t pos, const uint8_t *msg);
void LCD_I2C_CGRAM_WriteChar(uint8_t row, uint8_t col, uint8_t pos);

#endif	/* LCD_I2C_H */

