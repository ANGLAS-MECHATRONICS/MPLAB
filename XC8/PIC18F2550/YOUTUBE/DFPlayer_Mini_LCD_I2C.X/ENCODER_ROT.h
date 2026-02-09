#ifndef ENCODER_ROT_H
#define	ENCODER_ROT_H

//variables para el enconder
int16_t encoder;
uint8_t bit_anterior = 0;   
uint8_t bit_actual   = 0;
uint8_t bit_armado   = 0;

int8_t vol=10; //volumen inicial 

#define TRIS_SW  TRISCbits.RC2  //button  
#define TRIS_DT  PORTCbits.RC4  //A       
#define TRIS_CLK PORTCbits.RC5  //B       

#define SW  PORTCbits.RC2  //button 
#define DT  PORTCbits.RC4  //A      
#define CLK PORTCbits.RC5  //B      

#define PIN_IN   1
#define PIN_OUT  0

void Encoder_Init(void);
void Encoder_Run(void);

#endif	/* ENCODER_ROT_H */

