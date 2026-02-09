#include <xc.h>
#include "config.h"
#include "ADS1115.h"
#include "I2C.h"

unsigned long ADS1115_Read(char canal){
    unsigned int datoh;
    unsigned int datol;
    unsigned int dato;   
    unsigned char MSB;
    
    I2C_Start();
    I2C_Master_Wait();
    I2C_Master_Write(0b10010000); //mando la direccion 0x48 + el bit de escritura
    I2C_Master_Wait();
    I2C_Master_Write(0b00000001); //apunto al registro de configuracion
    I2C_Master_Wait();
    
    switch(canal){
        case 0: MSB = 0b11000001; break;  //AN0
        case 1: MSB = 0b11010001; break;  //AN1
        case 2: MSB = 0b11100001; break;  //AN2
        case 3: MSB = 0b11110001; break;} //AN3
    
    //PGA: +-6.144V, AIN+ = AINX and AIN- = GND, MODO CONVERSION CONTINUA
    I2C_Master_Write(MSB); //MSB del registro de connfiguracion
    I2C_Master_Wait();
    //128 SPS, Traditional comparator, active low, nonlatching, dis. ALERT/RDY
    I2C_Master_Write(0b10000011); //LSB del registro de connfiguracion
    I2C_Master_Wait();  
    I2C_Stop();
    I2C_Master_Wait();
    __delay_ms(8);  //tiempo minimo para volver a comunicarse 
     
    //Escribo o direcciono al registro de conversion
    I2C_Start();
    I2C_Master_Wait();
    I2C_Master_Write(0b10010000); //mando la direccion 0x48 + el bit de escritura
    I2C_Master_Wait();
    I2C_Master_Write(0b00000000);  //apunto al registro de conversion
    I2C_Master_Wait();
    I2C_Stop();
    I2C_Master_Wait();
    //Ya que estoy dentro del registro de conversion aqui LEO
    I2C_Repeated_Start(); 
    I2C_Master_Wait();
    I2C_Master_Write(0b10010001); //mando la direccion 0x48 + el bit de lectura
    I2C_Master_Wait();
    datoh = I2C_Master_Read(1);
    datol = I2C_Master_Read(0);
    dato = ((datoh<<8)|datol);
    I2C_Stop();
    I2C_Master_Wait();   
    __delay_ms(8);  //tiempo minimo para volver a comunicarse 
    return dato;    
}
