#ifndef TM1637_2_H
#define TM1637_2_H

#define CLK_HIGH_2 TRISBbits.TRISB3 = 1
#define CLK_LOW_2  TRISBbits.TRISB3 = 0

#define DIO_HIGH_2 TRISBbits.TRISB2 = 1
#define DIO_LOW_2  TRISBbits.TRISB2 = 0
#define DIO_IN_2 PORTBbits.RB2

void Start_2(void);//Función que inicia la comunicación en el display TM1637
void Write_Byte_2(unsigned char oneByte);
void Ack_2(void);
void Stop_2(void);

void TM1637_Init_2(uint8_t BRIGHT);
uint8_t segDig_2(uint8_t segment);
void TM1637_Dig_Num_2(uint8_t digito, uint8_t segment);
void TM1637_Numeros_2(uint8_t segDig_20, uint8_t segDig_21, uint8_t segDig_22, uint8_t segDig_23);
void TM1637_Clear_2(void);
void TM1637_2(uint16_t numero);

#endif  /* TM1637_2_H */

