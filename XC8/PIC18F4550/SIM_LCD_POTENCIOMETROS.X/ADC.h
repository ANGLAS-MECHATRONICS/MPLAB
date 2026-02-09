#ifndef ADC_H
#define	ADC_H
//Valores extraigos del datasheet del PIC18F4550
#define TAD_20 7
#define TAD_16 6
#define TAD_12 5
#define TAD_8  4
#define TAD_6  3
#define TAD_4  2
#define TAD_2  1
#define TAD_0  0

#define FOSC_2   0
#define FOSC_4   4
#define FOSC_8   1 
#define FOSC_16  5
#define FOSC_32  2
#define FOSC_64  6
#define FOSC_RC  3


void ADC_Init(char Tad, char Fosc);
unsigned int ADC_Read(unsigned char canal);

#endif	/* ADC_H */

