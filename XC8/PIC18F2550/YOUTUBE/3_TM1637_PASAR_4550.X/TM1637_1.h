#ifndef TM1637_1_H
#define TM1637_1_H

#define CLK_HIGH_1 TRISBbits.TRISB1 = 1
#define CLK_LOW_1  TRISBbits.TRISB1 = 0

#define DIO_HIGH_1 TRISBbits.TRISB0 = 1
#define DIO_LOW_1  TRISBbits.TRISB0 = 0
#define DIO_IN_1 PORTBbits.RB0

void Start_1(void);//Función que inicia la comunicación en el display TM1637
void Write_Byte_1(unsigned char oneByte);
void Ack_1(void);
void Stop_1(void);

void TM1637_Init_1(uint8_t BRIGHT);
uint8_t segDig_1(uint8_t segment);
void TM1637_Dig_Num_1(uint8_t digito, uint8_t segment);
void TM1637_Numeros_1(uint8_t segDig_10, uint8_t segDig_11, uint8_t segDig_12, uint8_t segDig_13);
void TM1637_Clear_1(void);
void TM1637_1(uint8_t numero);

#endif  /* TM1637_1_H */

