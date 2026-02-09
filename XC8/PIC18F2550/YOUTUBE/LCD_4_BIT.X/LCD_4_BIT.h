#ifndef LCD_4_BIT_H
#define	LCD_4_BIT_H

//RW conectar a GND
#define  TRIS_LCD_RS   TRISBbits.RB0
#define  TRIS_LCD_EN   TRISBbits.RB1
#define  TRIS_LCD_DB4  TRISBbits.RB2
#define  TRIS_LCD_DB5  TRISBbits.RB3
#define  TRIS_LCD_DB6  TRISBbits.RB4
#define  TRIS_LCD_DB7  TRISBbits.RB5

#define  LCD_RS   LATBbits.LB0
#define  LCD_EN   LATBbits.LB1
#define  LCD_DB4  LATBbits.LB2
#define  LCD_DB5  LATBbits.LB3
#define  LCD_DB6  LATBbits.LB4
#define  LCD_DB7  LATBbits.LB5

#define PIN_IN   1
#define PIN_OUT  0

//Todos estos valores los saco del datasheet del controlador ST7920
#define DISPLAY_CLEAR   0x01 //0b00000001 - 2ms
#define MODE_4_BITS     0x2C //0b00101100 - 37us
#define DISPLAY_ON      0x0C //0b00001100 - 37us
#define ENTRY_MODE_SET  0x06 //0b00000110 - 37us
#define RETURN_HOME     0x02 //0b00000010 - 1.52ms

// RS: REGISTER SELECT
// RS = 0 (IR:Instruccion Register) - Registro para configuracion de pantalla
// RS = 1 (DR:Data Register)        - Registro para acceder alas memorias RAM ROM

void LCD_Send_Byte(uint8_t byte);
void LCD_WriteData(uint8_t data);
void LCD_WriteCommand(uint8_t command);
void LCD_Init(void);
void LCD_ClearText(void);
void LCD_WriteText(uint8_t row, uint8_t col, char* string);

#endif	/* LCD_4_BIT_H */

