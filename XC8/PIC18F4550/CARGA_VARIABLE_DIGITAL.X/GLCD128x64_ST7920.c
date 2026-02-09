#include <xc.h>
#include "config.h"
#include "GLCD128x64_ST7920.h"

// RS: REGISTER SELECT
// RS = 0 (IR:Instruccion Register) - Registro para configuracion de pantalla
// RS = 1 (DR:Data Register)        - Registro para acceder alas memorias RAM ROM

// RESET
// RST = 0 - SI MANDAS A "0" SE RESETEA EL LCD
// RST = 1 - MODO FUNCIONANDO NORMAL

/*******************************************************************************
* FUNCION: GLCD_Send_Byte
*
* PARAMETROS:
* ~ byte
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Enviar un byte
*
* Ejemplo:
* Quiero enviar el dato 0b00010111
* BIT  |7|6|5|4|3|2|1|0|
* MSB  |0|0|0|1|0|1|1|1|  LSB
*  |------ FUNCION ------| |BIT|
*  (byte & (1 << 4)) >> 4 =  1
*  (byte & (1 << 5)) >> 5 =  0
*  (byte & (1 << 6)) >> 6 =  0
*  (byte & (1 << 7)) >> 7 =  0
* 
*  |------ FUNCION ------| |BIT|
*  (byte & (1 << 0)) >> 0 =  1
*  (byte & (1 << 1)) >> 1 =  1
*  (byte & (1 << 2)) >> 2 =  1
*  (byte & (1 << 3)) >> 3 =  0 
*******************************************************************************/
void GLCD_Send_Byte(unsigned char byte){  //escribir un BYTE     
    GLCD_EN = 1;     //Habilito EN para leer o escribir
    __delay_us(20); 
    //movemos el nible mas alto
    GLCD_DB4 = (byte & (1 << 4)) >> 4;
    GLCD_DB5 = (byte & (1 << 5)) >> 5;
    GLCD_DB6 = (byte & (1 << 6)) >> 6;
    GLCD_DB7 = (byte & (1 << 7)) >> 7;
    __delay_us(20);
    GLCD_EN = 0; //Desabilito EN 
    
    GLCD_EN = 1;
    __delay_us(20);
    // Then move the lower nibble
    GLCD_DB4 = (byte & (1 << 0)) >> 0;
    GLCD_DB5 = (byte & (1 << 1)) >> 1;
    GLCD_DB6 = (byte & (1 << 2)) >> 2;
    GLCD_DB7 = (byte & (1 << 3)) >> 3;
    __delay_us(20);
    GLCD_EN = 0;
}

/*******************************************************************************
* FUNCION: GLCD_WriteComamnd
*
* PARAMETROS:
* ~ byte de comando
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Enviar un byte de comando al controlador GLCD ST7920
*******************************************************************************/
void GLCD_WriteCommand(unsigned char command){ 
  GLCD_RS=0;
  GLCD_Send_Byte(command);
}

/*******************************************************************************
* FUNCION: GLCD_WriteData
*
* PARAMETROS:
* ~ byte de datos
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Enviar un byte de datos al controlador GLCD ST7920
*******************************************************************************/
void GLCD_WriteData(unsigned char data){ 
  GLCD_RS=1;
  GLCD_Send_Byte(data);
}


/*******************************************************************************
* FUNCION: GLCD_Init
*
* PARAMETROS:
* ~ void
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Configuro los pines del GLCD como salidas digitales
* Inicializar y borrar la pantalla GLCD
*******************************************************************************/
void GLCD_Init(){
    TRIS_GLCD_RS   = PIN_OUT;
    TRIS_GLCD_EN   = PIN_OUT;
    TRIS_GLCD_RST  = PIN_OUT;
    TRIS_GLCD_DB4  = PIN_OUT;
    TRIS_GLCD_DB5  = PIN_OUT;
    TRIS_GLCD_DB6  = PIN_OUT;
    TRIS_GLCD_DB7  = PIN_OUT;
     
    GLCD_RST=0;                         // iniciamos dando un reset
    __delay_ms(5);
    GLCD_RST=1;
    
    __delay_ms(50);                     // esperar un tiempo mayor  a 40ms para VDD estable
    
    GLCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand(MODE_4_BITS);     // function set, 4 bit mode otra vez segun datasheet
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand(DISPLAY_ON);      // display control on, cursor off, blink off
    __delay_ms(2);                      // esperar un tiempo >100uS
    GLCD_WriteCommand(DISPLAY_CLEAR);   // display control on, cursor off, blink off
    __delay_ms(20);                     // esperar un tiempo >10mS
    
    GLCD_WriteCommand(ENTRY_MODE_SET);  // cursor se mueve hacia la derecha, el contador de direcciones DDRAM (AC) más 1
    __delay_ms(2);                      // end configuracion inicial
    //end segun datasheet
    
    GLCD_WriteCommand(RETURN_HOME);     // Returns to home, el cursor se mueve al punto de inicio
    __delay_ms(2); 
}

/*******************************************************************************
* FUNCION: GLCD_ClearText
*
* PARAMETROS:
* ~ void
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Limpiar el texto de la pantalla
*******************************************************************************/
void GLCD_ClearText(){
  GLCD_WriteCommand(DISPLAY_CLEAR);
  __delay_ms(5);
}


//TEXTO
void GLCD_WriteText(unsigned char row, unsigned char col, char* string){
    //row -> 0,1,2,3        col -> 0,1,2,3,4,5,6,7
    switch (row) {
        case 0: col |= 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col |= 0x90;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col |= 0x88;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col |= 0x98;break; // operacion para agregar ala fila 3 su columna "x"
        default:col |= 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }

    GLCD_WriteCommand(col);
    //Funcion para mandar strings sin saber el tamaño de la cadena
    //while(*string != '\0')
    while (*string)
        GLCD_WriteData(*string++);
}

//NUMERO
void GLCD_Write(unsigned char row, unsigned char col, char inpChr){
    //row -> 0,1,2,3        col -> 0,1,2,3,4,5,6,7
    switch (row) {
        case 0: col |= 0x80;break; // operacion para agregar ala fila 0 su columna "x"
        case 1: col |= 0x90;break; // operacion para agregar ala fila 1 su columna "x"
        case 2: col |= 0x88;break; // operacion para agregar ala fila 2 su columna "x"
        case 3: col |= 0x98;break; // operacion para agregar ala fila 3 su columna "x"
        default:col |= 0x80;break; // fila 0 si ingresa un valor que no es del 0 al 3
    }

    GLCD_WriteCommand(col);
	GLCD_WriteData(inpChr);
}
/*******************************************************************************
* FUNCION: GLCD_EnableGraphics
*
* PARAMETROS:
* ~ void
*
* RETURN:
* ~ void
*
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
void GLCD_EnableGraphics(void){
  GLCD_WriteCommand(MODE_4_BITS);   //1ro DL=0 ó 4 bits mode  
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand(EXTENDED_INST); //2do RE=1, Cambio al modo de instruccion extendida (RE=1) 
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand(GRAPHIC_ON);    //3ro G=1,  Habilito modo graficos
  __delay_ms(1);
}

/*******************************************************************************
* FUNCION: GLCD_DisableGraphics
*
* PARAMETROS:
* ~ void
*
* RETURN:
* ~ void
*
* DESCRIPCION:
* Desabilita el modo de gráficos en la GLCD y vuelve al modo texto.
*******************************************************************************/
void GLCD_DisableGraphics(void){
  GLCD_WriteCommand(MODE_4_BITS);   //1ro DL=0, 4 bits mode  
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand(EXTENDED_INST); //2do RE=0, Cambio al modo de instruccion basicas 
  __delay_ms(1);                    //>72ms
  GLCD_WriteCommand(GRAPHIC_OFF);   //3ro G=0,  Deshabilito modo graficos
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
void GLCD_FillScreenGraphics(const unsigned char* graphic)
{
    GLCD_EnableGraphics();                                   // Habilito los graficos
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad superior de la pantalla
			{												// En el modo de instrucción extendida, se deben especificar las coordenadas verticales y horizontales antes de enviar datos. 
				GLCD_WriteCommand(0x80 | y);					// Primero se especifica la coordenada vertical de la pantalla. (0-31) 
    			GLCD_WriteCommand(0x80 | x);					// Luego se especifica la coordenada horizontal de la pantalla. (0-8) 
				GLCD_WriteData(graphic[2*x + 16*y]);			// Los datos del byte superior se envían a la coordenada. 
				GLCD_WriteData(graphic[2*x+1 + 16*y]);		// Los datos del byte inferior se envían a la coordenada. 
			}
		}
		else
		{
			for(x = 0; x < 8; x++)							// Dibuja la mitad inferior de la pantalla. 
			{												// Las acciones se realizan igual que la mitad superior de la pantalla. 
				GLCD_WriteCommand(0x80 | (y-32));			// La coordenada vertical debe reducirse a 0-31 ya que se trata de la otra mitad de la pantalla. 
    			GLCD_WriteCommand(0x88 | x);
				GLCD_WriteData(graphic[2*x + 16*y]);
				GLCD_WriteData(graphic[2*x+1 + 16*y]);
			}
		}
		
	}
}

void GLCD_ClearGraphics(void)
{
   // Esta función funciona de manera similar a LCD_FillScreenGraphics pero
   // solo se envían ceros a la pantalla en lugar de datos de una matriz. 
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			GLCD_WriteCommand(0x80 | y);
    		GLCD_WriteCommand(0x80);
		}
		else
		{
			GLCD_WriteCommand(0x80 | (y-32));
    		GLCD_WriteCommand(0x88);
		}
		for(x = 0; x < 8; x++)
		{
			GLCD_WriteData(0x00);
			GLCD_WriteData(0x00);
		}
	}
}