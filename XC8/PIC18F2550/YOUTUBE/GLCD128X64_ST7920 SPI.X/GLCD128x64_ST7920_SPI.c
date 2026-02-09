#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "GLCD128x64_ST7920_SPI.h"
#include "SPI.h"

// RS: REGISTER SELECT
// RS = 0 (IR:Instruccion Register) - Registro para configuracion de pantalla
// RS = 1 (DR:Data Register)        - Registro para acceder alas memorias RAM ROM

// RESET
// RST = 0 - SI MANDAS A "0" SE RESETEA EL LCD
// RST = 1 - MODO FUNCIONANDO NORMAL


void  GLCD_WriteCommand_SPI(uint8_t byte){ //RS = 0 (IR:Instruccion Register)
    //Revisar pag. 26 del datasheet del ST7920
    //ejemplo mando byte = 0b11111100
    uint8_t MSB,LSB; //variables para mandar en 2 bytes
    MSB = (byte & 0b11110000);    //separo del bit7 al bit4, luego formo un byte rellenando con ceros el resto (0b11110000)
    LSB = (uint8_t)((byte & 0b00001111)<<4); //separo del bit3 al bit0, luego formo un byte rellenando con ceros el resto (0b11000000)
    SS=1;
    __delay_us(25);
    SPI_Tx(0b11111000); //bit de sincronizacion pag.26 del datasheet de ST7920
    __delay_us(25);
    SPI_Tx(MSB);        //mando D7 D6 D5 D4 0 0 0 0
    __delay_us(25);
    SPI_Tx(LSB);        //mando D3 D2 D1 D0 0 0 0 0
    __delay_us(25);
    SS = 0;    
}

void  GLCD_WriteData_SPI(uint8_t byte){ // RS = 1 (DR:Data Register)
    //Revisar pag. 26 del datasheet del ST7920
    //ejemplo mando byte = 0b11111100
    uint8_t MSB,LSB; //variables para mandar en 2 bytes
    MSB = (byte & 0b11110000);    //separo del bit7 al bit4, luego formo un byte rellenando con ceros el resto (0b11110000)
    LSB = (uint8_t)((byte & 0b00001111)<<4); //separo del bit3 al bit0, luego formo un byte rellenando con ceros el resto (0b11000000)
    SS=1;
    __delay_us(25);
    SPI_Tx(0b11111010); //bit de sincronizacion pag.26 del datasheet de ST7920
    __delay_us(25);
    SPI_Tx(MSB);        //mando D7 D6 D5 D4 0 0 0 0
    __delay_us(25);
    SPI_Tx(LSB);        //mando D3 D2 D1 D0 0 0 0 0
    __delay_us(25);
    SS = 0;    
}
//Inicializart la LCD
void GLCD_Init_SPI(void){  
    SPI_Master_Init(MASTER_CLK_16,CLK1);
    
    TRIS_GLCD_RST  = PIN_OUT;
     
    GLCD_RST=0;                         // iniciamos dando un reset 
    __delay_ms(5);
    GLCD_RST=1;
    
    __delay_ms(50);                     // esperar un tiempo mayor  a 40ms para VDD estable
    
    GLCD_WriteCommand_SPI(MODE_8_BITS);     // function set, 4 bit mode
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand_SPI(MODE_8_BITS);     // function set, 4 bit mode otra vez segun datasheet
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand_SPI(DISPLAY_ON);      // display control on, cursor off, blink off
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand_SPI(DISPLAY_CLEAR);   // display control on, cursor off, blink off
    __delay_ms(20);                     // esperar un tiempo >10mS
    
    GLCD_WriteCommand_SPI(ENTRY_MODE_SET);  // cursor se mueve hacia la derecha, el contador de direcciones DDRAM (AC) más 1
    __delay_ms(2);                      // end configuracion inicial
    //end segun datasheet
    
    GLCD_WriteCommand_SPI(RETURN_HOME);     // Returns to home, el cursor se mueve al punto de inicio
    __delay_ms(2);
}

//Limpiar el texto de la pantalla
void GLCD_ClearText_SPI(void){
  GLCD_WriteCommand_SPI(DISPLAY_CLEAR);
  __delay_ms(5);
}


//Escribir solo texto
void GLCD_WriteText_SPI(uint8_t row, uint8_t col, char* string){
    //row -> 0,1,2,3        col -> 0,1,2,3,4,5,6,7
    switch (row) {
        case 0: col |= 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col |= 0x90;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col |= 0x88;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col |= 0x98;break; // operacion para agregar ala fila 3 su columna "x"
        default:col |= 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }

    GLCD_WriteCommand_SPI(col);
    //Funcion para mandar strings sin saber el tamaño de la cadena
    //while(*string != '\0')
    while (*string)
        GLCD_WriteData_SPI(*string++);
    
}

/*******************************************************************************
* DESCRIPCION:
* Habilita el modo de gráficos en la GLCD.
* Asegúrese de que no haya texto en la pantalla antes de utilizar esta función.
* Las instrucciones básicas (RE=0)se ocupan principalmente de la impresión de texto en la pantalla
* Las instrucciones extendidas (RE=1) se ocupan principalmente de dibujar imágenes en la pantalla.
* Las instrucciones extendidas (RE=1) también controlan si desea que el GLCD esté en modo de 4 o 8 bits
* Las instrucciones extendidas (RE=1) también puede habilitar gráficos o deshabilitarlo allí.
* En la misma instrucción no se pueden alterar DL, RE y G a la vez. 
* Asegúrese de cambiar primero DL o G y luego RE.
* Por lo anterior mandamos ese dato en 3 bytes diferentes
*******************************************************************************/
void GLCD_EnableGraphics_SPI(void){
  GLCD_WriteCommand_SPI(MODE_4_BITS);   //1ro DL=0 ó 4 bits mode  
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand_SPI(EXTENDED_INST); //2do RE=1, Cambio al modo de instruccion extendida (RE=1) 
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand_SPI(GRAPHIC_ON);    //3ro G=1,  Habilito modo graficos
  __delay_ms(1);
}


//Desabilita el modo de gráficos en la GLCD y vuelve al modo texto.
void GLCD_DisableGraphics_SPI(void){
  GLCD_WriteCommand_SPI(MODE_4_BITS);   //1ro DL=0, 4 bits mode  
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand_SPI(EXTENDED_INST); //2do RE=0, Cambio al modo de instruccion basicas 
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand_SPI(GRAPHIC_OFF);   //3ro G=0,  Deshabilito modo graficos
  __delay_ms(1);
}

/*******************************************************************************
* FUNCION: GLCD_FillScreenGraphics
*
* PARAMETERS:
* ~ un puntero constante a una matriz de gráficos (1024 bytes en total)
* ~ (128x64)=8192bits=1024bytes
* RETURN:
* ~ void
*
* DESCRIPTIONS:
* Llenar la pantalla con los gráficos descritos en una matriz de 1024 bytes 
*******************************************************************************/
void GLCD_FillScreenGraphics_SPI(const uint8_t* graphic)
{
    GLCD_EnableGraphics_SPI();                                   // Habilito los graficos
	uint8_t x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad superior de la pantalla
			{												// En el modo de instrucción extendida, se deben especificar las coordenadas verticales y horizontales antes de enviar datos. 
				GLCD_WriteCommand_SPI(0x80 | y);					// Primero se especifica la coordenada vertical de la pantalla. (0-31) 
    			GLCD_WriteCommand_SPI(0x80 | x);					// Luego se especifica la coordenada horizontal de la pantalla. (0-8) 
				GLCD_WriteData_SPI(graphic[2*x + 16*y]);			// Los datos del byte superior se envían a la coordenada. 
				GLCD_WriteData_SPI(graphic[2*x+1 + 16*y]);		// Los datos del byte inferior se envían a la coordenada. 
			}
		}
		else
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad inferior de la pantalla. 
			{												// Las acciones se realizan igual que la mitad superior de la pantalla. 
				GLCD_WriteCommand_SPI(0x80 | (y-32));			// La coordenada vertical debe reducirse a 0-31 ya que se trata de la otra mitad de la pantalla. 
    			GLCD_WriteCommand_SPI(0x88 | x);
				GLCD_WriteData_SPI(graphic[2*x + 16*y]);
				GLCD_WriteData_SPI(graphic[2*x+1 + 16*y]);
			}
		}
		
	}
}

void GLCD_FillScreenGraphics_Invert_SPI(const uint8_t* graphic)
{
    GLCD_EnableGraphics_SPI();                                   // Habilito los graficos
	uint8_t x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad superior de la pantalla
			{												// En el modo de instrucción extendida, se deben especificar las coordenadas verticales y horizontales antes de enviar datos. 
				GLCD_WriteCommand_SPI(0x80 | y);					// Primero se especifica la coordenada vertical de la pantalla. (0-31) 
    			GLCD_WriteCommand_SPI(0x80 | x);					// Luego se especifica la coordenada horizontal de la pantalla. (0-8) 
				GLCD_WriteData_SPI(~graphic[2*x + 16*y]);			// Los datos del byte superior se envían a la coordenada. 
				GLCD_WriteData_SPI(~graphic[2*x+1 + 16*y]);		// Los datos del byte inferior se envían a la coordenada. 
			}
		}
		else
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad inferior de la pantalla. 
			{												// Las acciones se realizan igual que la mitad superior de la pantalla. 
				GLCD_WriteCommand_SPI(0x80 | (y-32));			// La coordenada vertical debe reducirse a 0-31 ya que se trata de la otra mitad de la pantalla. 
    			GLCD_WriteCommand_SPI(0x88 | x);
				GLCD_WriteData_SPI(~graphic[2*x + 16*y]);
				GLCD_WriteData_SPI(~graphic[2*x+1 + 16*y]);
			}
		}
		
	}
}

void GLCD_ClearGraphics_SPI(void)
{
   // Esta función funciona de manera similar a LCD_FillScreenGraphics pero
   // solo se envían ceros a la pantalla en lugar de datos de una matriz. 
	GLCD_EnableGraphics_SPI();
    uint8_t x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			GLCD_WriteCommand_SPI(0x80 | y);
    		GLCD_WriteCommand_SPI(0x80);
		}
		else
		{
			GLCD_WriteCommand_SPI(0x80 | (y-32));
    		GLCD_WriteCommand_SPI(0x88);
		}
		for(x = 0; x < 8; x++)
		{
			GLCD_WriteData_SPI(0x00);
			GLCD_WriteData_SPI(0x00);
		}
	}
    GLCD_DisableGraphics_SPI();
}
