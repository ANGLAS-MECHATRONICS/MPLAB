#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "SPI.h"

void SPI_Master_Init(uint8_t MS_CLK_SS, uint8_t Forma_Onda){
    //Configurara los pines a utilizar
    TRIS_SS  = PIN_OUT;
    TRIS_SDO = PIN_OUT;
    TRIS_SDI = PIN_IN;
    TRIS_SCL = PIN_OUT; 
    
    switch(Forma_Onda){
        case CLK0: SSPCON1bits.CKP=0;
                   SSPSTATbits.CKE=0;              
                   break;
        case CLK1: SSPCON1bits.CKP=1;
                   SSPSTATbits.CKE=0;              
                   break;      
        case CLK2: SSPCON1bits.CKP=0;
                   SSPSTATbits.CKE=1;              
                   break;
        case CLK3: SSPCON1bits.CKP=1;
                   SSPSTATbits.CKE=1;              
                   break;                    
    }
    
    SSPSTATbits.SMP = SMP_MIDDLE; //el dato va ser leido en el medio o al final
    SSPCON1bits.SSPM = MS_CLK_SS; //modo maestro o slave
    SSPCON1bits.SSPEN = ENABLE;   //habilito el puerto SPI 
}

void SPI_Slave_Init(uint8_t MS_CLK_SS, uint8_t Forma_Onda){
    //Configurara los pines a utilizar
    TRIS_SS  = PIN_IN;  //el maestro la produce y yo la leo
    TRIS_SDO = PIN_OUT;
    TRIS_SDI = PIN_IN;
    TRIS_SCL = PIN_IN; //el maestro la produce y yo la leo
    
    switch(Forma_Onda){
        case CLK0: SSPCON1bits.CKP=0;
                   SSPSTATbits.CKE=0;              
                   break;
        case CLK1: SSPCON1bits.CKP=1;
                   SSPSTATbits.CKE=0;              
                   break;      
        case CLK2: SSPCON1bits.CKP=0;
                   SSPSTATbits.CKE=1;              
                   break;
        case CLK3: SSPCON1bits.CKP=1;
                   SSPSTATbits.CKE=1;              
                   break;                    
    }
    
    SSPSTATbits.SMP = 0; //datasheet dice en modo SLAVE, clarear ese bit 
    SSPCON1bits.SSPM = MS_CLK_SS; //modo maestro o slave
    SSPCON1bits.SSPEN = ENABLE;   //habilito el puerto SPI 
}

void SPI_Tx(uint8_t dato){//Funcion para enviar un dato 
    SSPBUF = dato;        //cargamos el dato al buffer SSPBUF  
    while(SSPSTATbits.BF==0); //mientras la transmision de dato no se completa se queda ahi
    //segun mis pruebas el bit BF no funciona bien, es por eso que agrego este delay
    __delay_us(20);
}

uint8_t SPI_Rx(){ //Funcion para leer un dato
    return SSPBUF; //leemos el buffer SSPBUF
}

uint8_t SPI_Tx_Rx(uint8_t dato){ //Funcion para enviar un dato y leer su respuesta
    uint8_t rx;         //variable para almacenar la respuesta o recepcion
    SSPBUF = dato;      //cargamos el dato al buffer SSPBUF
    while(SSPSTATbits.BF==0); //mientras la transmision de dato no se completa se queda ahi
    rx = SSPBUF; //despues de enviar, leemos la respuesta o recepcion
    return rx;   
}