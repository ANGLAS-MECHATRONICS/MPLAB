#ifndef MCP4131_H
#define	MCP4131_H
/*
 * Las conexiones a realizar estan el pa pag.41 del datasheet en:
 * Typical MCP41X1 SPI Interface Connections (Host Controller Hardware SPI)
 * donde R1 = 100ohmios
 */

////Solo el comando de lectura y el comando de escritura usan el byte de datos
//pag 47 del datasheet AD3 AD2 AD1 AD0  C1  C0  D9  D8     BYTE DATOS
//                      0   0   0   0   X   X   0   0    0 0 0 0 0 0 0 0

//La memoria de datos tiene solo 9 bits de ancho, por lo que el dispositivo ignora el MSb.
//D9, es el MSB que se ignora, no importa su valor

//AD3:AD0 (pag 48) - La ubicación de la memoria a la que se accede está contenida en los bits AD3:AD0 del byte de comando
#define MCP4131_READ_DATA  0b00001100   // + byte(0-128) = 16bits a enviar
#define MCP4131_WRITE_DATA 0b00000000   // + byte(0-128) = 16bits a enviar
#define MCP4131_INCREMENT  0b00000100   //8bits (enviar solo este comando para incrementar)
#define MCP4131_DECREMENT  0b00001000   //8bits (enviar solo este comando para decrementar)

void MCP4131_Init(void);
void MCP4131_Write(uint8_t value);
uint8_t MCP4131_Read(void); //lee el valor de la memoria RAM del MCP4131 (al quitar la alimentacion perdemos este valor, porque no es una EEPROM)
void  MCP4131_Increment(void);
void  MCP4131_Decrement(void);

#endif	/* MCP4131_H */

