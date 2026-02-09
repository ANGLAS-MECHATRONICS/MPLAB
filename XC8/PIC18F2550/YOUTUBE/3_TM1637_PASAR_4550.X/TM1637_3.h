#ifndef TM1637_3_H
#define TM1637_3_H

#define CLK_HIGH_3 TRISBbits.TRISB5 = 1
#define CLK_LOW_3  TRISBbits.TRISB5 = 0

#define DIO_HIGH_3 TRISBbits.TRISB4 = 1
#define DIO_LOW_3  TRISBbits.TRISB4 = 0
#define DIO_IN_3 PORTBbits.RB4

void Start_3(void);//Función que inicia la comunicación en el display TM1637
void Write_Byte_3(unsigned char oneByte);
void Ack_3(void);
void Stop_3(void);

void TM1637_Init_3(uint8_t BRIGHT);
uint8_t segDig_3(uint8_t segment);
void TM1637_Dig_Num_3(uint8_t digito, uint8_t segment);
void TM1637_Numeros_3(uint8_t segDig_30, uint8_t segDig_31, uint8_t segDig_32, uint8_t segDig_33);
void TM1637_Clear_3(void);
void TM1637_3(uint16_t numero);

#endif  /* TM1637_3_H */

