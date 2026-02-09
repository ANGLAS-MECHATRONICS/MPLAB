
#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "I2C.h"

void I2C_Master_Init(uint32_t clock){
    TRISCbits.TRISC3 = PIN_IN;
    TRISCbits.TRISC4 = PIN_IN;
    
    SSPCON = 0x28;
    SSPCON2 = 0x00;
    SSPSTAT = 0x00;
    SSPADD = (uint8_t)((_XTAL_FREQ/(4.0*clock))-1);
}
 
void I2C_Master_Wait(){
  while ((SSPSTAT & 0x04) || (SSPCON2 & 0x1F));
}
 
void I2C_Start(){
  I2C_Master_Wait();
  SEN = 1;
}
 
void I2C_Master_RepeatedStart()
{
  I2C_Master_Wait();
  RSEN = 1;
}
 
void I2C_Stop(){
  I2C_Master_Wait();
  PEN = 1;
}
 
void I2C_ACK(void){
  ACKDT = 0; // 0 -> ACK
  I2C_Master_Wait();
  ACKEN = 1; // Send ACK
}
 
void I2C_NACK(void){
  ACKDT = 1; // 1 -> NACK
  I2C_Master_Wait();
  ACKEN = 1; // Send NACK
}
 
uint8_t I2C_Master_Write(uint8_t data){
  I2C_Master_Wait();
  SSPBUF = data;
  while(!SSPIF); // Wait Until Completion
  SSPIF = 0;
  return ACKSTAT;
}
 
uint8_t I2C_Master_Read(void){
  //---[ Receive & Return A Byte ]---
  I2C_Master_Wait();
  RCEN = 1; // Enable & Start Reception
  while(!SSPIF); // Wait Until Completion
  SSPIF = 0; // Clear The Interrupt Flag Bit
  I2C_Master_Wait();
  return SSPBUF; // Return The Received Byte
}