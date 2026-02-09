#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "MCP4725.h"
#include "I2C.h"

//La direccion del MCP4724 tiene 3 bits (A2 A1 A0)
//A2 y A1 esta programadas por defecto en "0"
//A0 nos da la direccion del dispositivo A0=0(pin A0 a GND) o A0=1(pin A0 a VCC)
//Es decir solo podemos conectar 2 MCP4725 con esas 2 direcciones.
//Mando el pin A0 del MCP4725 a GND para tener la direccio "000"

void MCP4725_Out_EEPROM(uint16_t out){ //genera una salida de 0-5V del dac y guarda el dato en su memoria eeprom 
    //Pag.19 del datasheet del MCP4725
    I2C_Start();
    I2C_Master_Wait();
   
    I2C_Master_Write(0b11000000); //mando el codigo del dispositivo 1100 + direccion 000(A2=0, A1=0, A0=0) + el bit de escritura "0"
    I2C_Master_Wait();   
    //mando comando de escritura 010(C2=0, C1=1, C0=1) "Write DAC Register & EEPROM" para cargar bits de configuración y código de datos en el registro DAC y eeprom
    //mando 00=XX + Modo Normal 00 (PD1=0, PD0=0) + 0=X   
    I2C_Master_Write(0b01100000); 
    I2C_Master_Wait();  
    //mando el dato en formato de 12bits ejemplo: numero = 0b111100001100
    I2C_Master_Write((uint8_t)(out >> 4)); //mando 8 bits (mando del bit11 al bit4) "11110000"
    I2C_Master_Wait();
    //mando los 4 bits restantes(del bit3 al bit0) "1100", y armo un byte(8bits) rellenando con ceros lo demas.
    I2C_Master_Write( (uint8_t)((out & 0b1111)<<4) ); //byte armado = "11000000"
    I2C_Master_Wait();
    
    I2C_Stop();
    I2C_Master_Wait();
}

void MCP4725_Out(uint16_t out){//genera una salida de 0-5V del dac y no guarda el dato en su memoria eeprom 
    //Pag.19 del datasheet del MCP4725
    I2C_Start();
    I2C_Master_Wait();
   
    I2C_Master_Write(0b11000000); //mando el codigo del dispositivo 1100 + direccion 000(A2=0, A1=0, A0=0) + el bit de escritura "0"
    I2C_Master_Wait();   
    //mando comando de escritura 010(C2=0, C1=1, C0=0) "Write DAC Register" para cargar bits de configuración y código de datos en el registro DAC
    //mando 00=XX + Modo Normal 00 (PD1=0, PD0=0) + 0=X   
    I2C_Master_Write(0b01000000); 
    I2C_Master_Wait();  
    //mando el dato en formato de 12bits ejemplo: numero = 0b111100001100
    I2C_Master_Write((uint8_t)(out >> 4)); //mando 8 bits (mando del bit11 al bit4) "11110000"
    I2C_Master_Wait();
    //mando los 4 bits restantes(del bit3 al bit0) "1100", y armo un byte(8bits) rellenando con ceros lo demas.
    I2C_Master_Write( (uint8_t)((out & 0b1111)<<4) ); //byte armado = "11000000"
    I2C_Master_Wait();
    
    I2C_Stop();
    I2C_Master_Wait();
}

uint16_t MCP4725_Read(void){ //funcion para leer la EEPROM del MCP4725
    //Pag.20 del datasheet del MCP4725
    uint8_t byte2,byte3,byte4,byte5,byte6;
    uint16_t dato;
    
    I2C_Start();
    I2C_Master_Wait();
    //1er byte
    I2C_Master_Write(0b11000001); //mando el codigo del dispositivo 1100 + direccion 000(A2=0, A1=0, A0=0) + el bit de lectura "1"
    I2C_Master_Wait(); 
    
    byte2 = I2C_Master_Read(4);//leo el 2nd byte
    byte3 = I2C_Master_Read(3);//leo el 3rd byte
    byte4 = I2C_Master_Read(2);//leo el 4th byte
    byte5 = I2C_Master_Read(1);//leo el 5th byte
    byte6 = I2C_Master_Read(0);//leo el 6th byte

    dato = ( ( (uint16_t)byte5 << 8 ) | byte6 ); //armo el dato de 12bits EEPROM Data
    
    I2C_Stop();
    I2C_Master_Wait();
    
    return dato;  
}