#ifndef ENCODER_ROT_H
#define	ENCODER_ROT_H
  
#define TRIS_SW  PORTCbits.RC4  //button
#define TRIS_DT  TRISAbits.RA3  //A
#define TRIS_CLK PORTCbits.RC5  //B

#define SW  PORTCbits.RC4  //button
#define DT  PORTAbits.RA3  //A
#define CLK PORTCbits.RC5  //B

#define PIN_IN   1
#define PIN_OUT  0

void Encoder_Init(void);
  
#endif	/* XC_HEADER_TEMPLATE_H */

