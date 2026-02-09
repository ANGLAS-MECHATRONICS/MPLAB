#ifndef SERVO_H
#define	SERVO_H


uint32_t t; // rango de valores que tomara el TMR0 65535 - 59536 
uint8_t flagServo=1;

uint32_t pulseTMR0(uint32_t Tiempo);
void servomotor(uint8_t grados);
void servoTMR0(uint8_t pinServo, uint32_t t);

typedef struct{
    uint8_t pinServo;
    uint32_t pulseMin;
    uint32_t pulseMax;
}Servo;

void servoWrite(Servo servo, uint8_t grados);

#endif	/* SERVO_H */

