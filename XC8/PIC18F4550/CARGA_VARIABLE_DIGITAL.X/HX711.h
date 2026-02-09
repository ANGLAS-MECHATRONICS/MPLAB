#ifndef HX711_H
#define	HX711_H

#define TRIS_DT1  TRISCbits.RC1
#define TRIS_SCK  TRISCbits.RC2

#define DT1  PORTCbits.RC1 
#define SCK  LATCbits.LC2

#define PIN_IN   1
#define PIN_OUT  0

void HX711_Init(void);
char HX711_Pulso(void);
signed long HX711_Read(char ganancia);
signed long HX711_Promedio(unsigned char veces,unsigned char ganancia);

#endif	/* HX711_H */

