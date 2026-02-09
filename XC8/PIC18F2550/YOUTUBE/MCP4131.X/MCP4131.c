#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "MCP4131.h"
#include "SPI.h"

void MCP4131_Init(void){  
    //segun datasheet de MCP4131 solo funciona en los modos 00 y 11 del SPI
    //Pero la unica forma en la que me funciono es en el modo 01
    SPI_Master_Init(MASTER_CLK_16,CLK2);
    SS = 1;
}

void  MCP4131_Write(uint8_t value){ //0 - 128 (128 valores), 0=124ohmios y 128=46.8kohmios para 50kOhmios
    //value = value<<1;
    SS = 0;
    SPI_Tx(MCP4131_WRITE_DATA);
    SPI_Tx(value);//viendo el analizador logico incrementa en pasos de 2, por eso lo multiplico
    SS = 1;
}

uint8_t MCP4131_Read(void){
    uint8_t data1;
    SS = 0;
    SPI_Tx(MCP4131_READ_DATA); 
    SPI_Rx();
    SPI_Tx(255); //255 inicia en 64, en la mitad del pot digital, y cuando reinicias mantiene el valor
    data1 = SPI_Rx();
    SS = 1; 
    return data1;
}

void  MCP4131_Increment(void){ //0 - 128 (128 valores), 0=124ohmios y 128=46.8kohmios para 50kOhmios
    SS = 0;
    SPI_Tx(MCP4131_INCREMENT);  
    SS = 1;
}

void  MCP4131_Decrement(void){ //0 - 128 (128 valores), 0=124ohmios y 128=46.8kohmios para 50kOhmios
    SS = 0;
    SPI_Tx(MCP4131_DECREMENT);  
    SS = 1;
}
