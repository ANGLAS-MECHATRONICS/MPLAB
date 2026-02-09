#ifndef SPI_H
#define	SPI_H

//Defino los pines de SPI del uC 
#define TRIS_SDO TRISCbits.RC7  // R/W   (SID)
#define TRIS_SDI TRISBbits.RB0
#define TRIS_SCL TRISBbits.RB1  // E     (SCLK)
#define TRIS_SS  TRISAbits.RA5  // RS    (CS)
#define SS       LATAbits.LA5

//entrada o salida
#define PIN_IN  1
#define PIN_OUT 0

//habilitar o desabilitar
#define ENABLE  1
#define DISABLE 0

//Bits del registro SSPCON1 > SSPM3:SSPM0(MS_CLK_SS)
//Seleecion de  modo maestro o esclavo
#define MASTER_CLK_4     0   //0000
#define MASTER_CLK_16    1   //0001
#define MASTER_CLK_64    2   //0010
#define MASTER_CLK_TMR0  3   //0011
#define SLAVE_SS         4   //0100
#define SLAVE_GPIO       5   //0101

//Registro SSPSTAT bit 7:SMP
#define SMP_MIDDLE 0
#define SMP_END    1

//Forma de onda del reloj SCK, pag. 203
#define CLK0 0
#define CLK1 1
#define CLK2 2
#define CLK3 3

void SPI_Master_Init(uint8_t MS_CLK_SS, uint8_t Forma);
void SPI_Slave_Init(uint8_t MS_CLK_SS, uint8_t Forma);
void SPI_Tx(uint8_t dato);
uint8_t SPI_Rx();
uint8_t SPI_Tx_Rx(uint8_t dato);


#endif	/* SPI_H */

