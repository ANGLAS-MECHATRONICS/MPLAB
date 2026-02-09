#ifndef I2C_H
#define	I2C_H

#define PIN_IN   1
#define PIN_OUT  0

void I2C_Master_Init(long clock);
void I2C_Master_Wait(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Repeated_Start(void);
void I2C_Master_Write(char dato);
unsigned char I2C_Master_Read(unsigned char ACK);

#endif	/* I2C_H */

