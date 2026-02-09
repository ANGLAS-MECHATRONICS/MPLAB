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

#define AN0_ANALOG          0x0E
#define AN0_AN1_ANALOG      0x0D
#define AN0_TO_AN2_ANALOG   0x0C
#define AN0_TO_AN3_ANALOG   0x0B
#define AN0_TO_AN4_ANALOG   0x0A
#define AN0_TO_AN5_ANALOG   0x09
#define AN0_TO_AN6_ANALOG   0x08
#define AN0_TO_AN7_ANALOG   0x07
#define AN0_TO_AN8_ANALOG   0x06
#define AN0_TO_AN9_ANALOG   0x05
#define AN0_TO_AN10_ANALOG  0x04
#define AN0_TO_AN11_ANALOG  0x03
#define ALL_ANALOG          0x00


void ADC_Init(uint8_t Tad, uint8_t Fosc, uint8_t ANALOG_PINS);
uint16_t ADC_Read(uint8_t canal);

#endif	/* ADC_H */

