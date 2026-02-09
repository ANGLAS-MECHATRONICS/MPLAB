#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "EEPROM.h"

void eeprom_writex(unsigned char dir, char data){
    EEADR = dir;
    EEDATA = data;
    EECON1bits.EEPGD = 0; //Acceder a la memoria EEPROM
    EECON1bits.CFGS = 0;  // =
    EECON1bits.WREN = 1;
    INTCONbits.GIE = 0;
    EECON2 = 0x55;
    EECON2 = 0x0AA;
    EECON1bits.WR = 1;   //Inicializa la escritura
    INTCONbits.GIE = 1;
    while(!PIR2bits.EEIF);
    PIR2bits.EEIF = 0;
    EECON1bits.WREN = 0;  //Apagando la escritura
    //__delay_us(300);
}

unsigned char eeprom_readx(unsigned char address ){
    unsigned char data;
    EEADR = address; // wite the required address
    EECON1 &= 0x3F; // EEPGD = 0, CFGS = 0, all other bits are kept unchanged
    EECON1 |= 0x01; // RD = 1, all other bits are kept unchanged
    while ( EECON1 & 0x01 ); // wait till RD becomes 0
    data = EEDATA; // read the data from the data register
    return data;

}

