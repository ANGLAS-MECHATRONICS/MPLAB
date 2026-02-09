#ifndef HC_SR04_H
#define	HC_SR04_H

#define TRIS_PIN_TRIG TRISAbits.RA0
#define TRIS_PIN_ECHO TRISAbits.RA1

#define PIN_TRIG LATAbits.LA0   
#define PIN_ECHO PORTAbits.RA1

void HC_SR04_Init(void);
uint16_t ObtenerDistancia(void);

#endif	/* HC_SR04_H */

