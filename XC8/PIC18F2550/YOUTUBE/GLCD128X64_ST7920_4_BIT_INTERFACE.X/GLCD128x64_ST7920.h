#ifndef GLCD128x64_ST7920_H
#define	GLCD128x64_ST7920_H

//Pin de R/W va conectado a GND
#define  TRIS_GLCD_RS   TRISBbits.RB1
#define  TRIS_GLCD_EN   TRISBbits.RB2  //E
#define  TRIS_GLCD_RST  TRISBbits.RB3
#define  TRIS_GLCD_DB4  TRISBbits.RB4
#define  TRIS_GLCD_DB5  TRISBbits.RB5
#define  TRIS_GLCD_DB6  TRISBbits.RB6
#define  TRIS_GLCD_DB7  TRISBbits.RB7

#define  GLCD_RS   LATBbits.LB1
#define  GLCD_EN   LATBbits.LB2
#define  GLCD_RST  LATBbits.LB3
#define  GLCD_DB4  LATBbits.LB4
#define  GLCD_DB5  LATBbits.LB5
#define  GLCD_DB6  LATBbits.LB6
#define  GLCD_DB7  LATBbits.LB7

#define PIN_IN   1
#define PIN_OUT  0
//Todos estos valores los saco del datasheet del controlador ST7920
#define DISPLAY_CLEAR   0x01 //0b00000001 - 1.6ms
#define MODE_4_BITS     0x20 //0b00100000 - 72us
#define MODE_8_BITS     0x30 //0b00110000 - 72us
#define DISPLAY_ON      0x0C //0b00001100 - 72us
#define ENTRY_MODE_SET  0x06 //0b00000110 - 72us
#define RETURN_HOME     0x02 //0b00000010 - 72us

#define GRAPHIC_ON      0x26 //0b00100110 - 72us
#define GRAPHIC_OFF     0x20 //0b00100000 - 72us 
#define EXTENDED_INST   0x24 //0b00100100 - 72us 
#define BASIC_INST      0x20 //0b00100000 - 72us 


void GLCD_Send_Byte(uint8_t byte);

void GLCD_WriteCommand(uint8_t command);
void GLCD_WriteData(uint8_t data);
void GLCD_Init(void);
void GLCD_ClearText(void);
void GLCD_WriteText(uint8_t row, uint8_t col, char* string); //escribe varios caracteres

void GLCD_EnableGraphics(void);
void GLCD_DisableGraphics(void);

void GLCD_FillScreenGraphics(const uint8_t* graphic);
void GLCD_FillScreenGraphics_Invert(const uint8_t* graphic);
void GLCD_ClearGraphics(void);

#endif	/* XC_HEADER_TEMPLATE_H */

