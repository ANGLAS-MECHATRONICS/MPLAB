#include <xc.h>
#include "config.h"
#include "SPI_SOFT_LIB.h"

void SPI_SOFT_INIT(void){
    TRIS_SDI = PIN_IN;
    TRIS_SDO = PIN_OUT;
    TRIS_SCL = PIN_OUT;
    TRIS_SS  = PIN_OUT;  
}

void SPI_SOFT_TX(char cmd){//mandar datos
    for(int j=0;j<8;j++){    
        SCL=0;          
        SDO = ((cmd<<j)& 0x80)?1:0;//operador ternario condicional?TRUE:FALSE; 
        SCL=1;    
    }
}

char SPI_SOFT_RX(void){
    char paquete=0;
    for(int j=7;j>=0;j--){
        SCL=0;
        paquete = paquete + (SDI << j);
        SCL=1;
    }
    return paquete;
}