#ifndef SPI_SOFT_LIB_H
#define	SPI_SOFT_LIB_H

#include <xc.h>


#define TRIS_SDI TRISDbits.RD3 
#define TRIS_SDO TRISDbits.RD0
#define TRIS_SCL TRISDbits.RD2
#define TRIS_SS  TRISDbits.RD1

#define SDI PORTDbits.RD3
#define SDO LATDbits.LD0
#define SCL LATDbits.LD2
#define SS  LATDbits.LD1

void SPI_SOFT_INIT(void);
void SPI_SOFT_TX(char cmd);
char SPI_SOFT_RX(void);

#define PIN_IN   1
#define PIN_OUT  0

#endif

