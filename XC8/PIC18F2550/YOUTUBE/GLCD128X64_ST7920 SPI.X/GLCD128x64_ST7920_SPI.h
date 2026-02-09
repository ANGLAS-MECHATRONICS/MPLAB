#ifndef GLCD128X64_ST7920_SPI_H
#define	GLCD128X64_ST7920_SPI_H

#define  TRIS_GLCD_RST  TRISBbits.RB3
#define  GLCD_RST  LATBbits.LB3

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

void GLCD_WriteCommand_SPI(uint8_t command);
void GLCD_WriteData_SPI(uint8_t data);
void GLCD_Init_SPI(void);
void GLCD_ClearText_SPI(void);
void GLCD_WriteText_SPI(uint8_t row, uint8_t col, char* string); //escribe varios caracteres

void GLCD_EnableGraphics_SPI(void);
void GLCD_DisableGraphics_SPI(void);

void GLCD_FillScreenGraphics_SPI(const uint8_t* graphic);
void GLCD_FillScreenGraphics_Invert_SPI(const uint8_t* graphic);
void GLCD_ClearGraphics_SPI(void);

#endif	/* GLCD128X64_ST7920_SPI_H */

