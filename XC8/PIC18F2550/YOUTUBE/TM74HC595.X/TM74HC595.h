#ifndef TM74HC595_H
#define	TM74HC595_H
 
#define SH_CP LATAbits.LA0   //SCLK (PIN 11 DEL 74HC595, SRCLK) 
#define ST_CP LATAbits.LA1   //RCLK (PIN 12 DEL 74HC595, RCLK) 
#define DATA  LATAbits.LA2   //DIO  (PIN 14 DEL 74HC595, DS) 
 
uint8_t contDisplay=0;

void datashift(uint8_t valor);  //control de los 7 segmentos o leds internos 
void dig(uint8_t digito);       //control de los digitos
void display(uint8_t number);   //digito a mostrar 0-9
void TM74HC595(uint16_t numero);//numero a mostrar 0-9999

#endif	/* XC_HEADER_TEMPLATE_H */

