#ifndef HC_SR04_H
#define	HC_SR04_H

#define TRIS_PIN_TRIG TRISBbits.RB2
#define TRIS_PIN_ECHO TRISBbits.RB3

#define PIN_TRIG LATBbits.LB2
#define PIN_ECHO PORTBbits.RB3

void HC_SR04_Init(void);
uint16_t ObtenerDistancia(void);

#endif	/* HC_SR04_H */

