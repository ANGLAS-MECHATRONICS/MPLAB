#ifndef TM1637_H
#define	TM1637_H

#define CLK_HIGH TRISCbits.TRISC6 = 1 //coloco como entrada ya que tiene resistencia pull-up, entonces ese pin se pone en HIGH
#define CLK_LOW  TRISCbits.TRISC6 = 0; LATCbits.LATC6=0; //coloco como salida e inicializo en 0

#define DIO_HIGH TRISCbits.TRISC7 = 1 //coloco como entrada ya que tiene resistencia pull-up, entonces ese pin se pone en HIGH
#define DIO_LOW  TRISCbits.TRISC7 = 0; LATCbits.LATC7=0; //coloco como salida e inicializo en 0
#define DIO_IN   PORTCbits.RC7

void Start(void);//Función que inicia la comunicación en el display TM1637
void Write_Byte(unsigned char oneByte);
void Ack(void);
void Stop(void);

void TM1637_Init(uint8_t BRIGHT);
uint8_t segDig(uint8_t segment);
void TM1637_Dig_Num(uint8_t digito, uint8_t segment);
void TM1637_Numeros(uint8_t segD0, uint8_t segD1, uint8_t segD2, uint8_t segD3);
void TM1637_Clear(void);
void TM1637(uint16_t numero);

#endif	/* TM1637_H */

