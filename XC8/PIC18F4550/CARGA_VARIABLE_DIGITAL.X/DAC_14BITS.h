#ifndef DAC_14BITS_H
#define	DAC_14BITS_H

//pines DAC 14bits
#define TRIS_BIT_0  TRISEbits.RE0    
#define TRIS_BIT_1  TRISEbits.RE1   
#define TRIS_BIT_2  TRISEbits.RE2   
#define TRIS_BIT_3  TRISDbits.RD0  
#define TRIS_BIT_4  TRISDbits.RD1 
#define TRIS_BIT_5  TRISDbits.RD2 
#define TRIS_BIT_6  TRISDbits.RD3 
#define TRIS_BIT_7  TRISCbits.RC6 
#define TRIS_BIT_8  TRISCbits.RC7
#define TRIS_BIT_9  TRISDbits.RD4 
#define TRIS_BIT_10 TRISDbits.RD5 
#define TRIS_BIT_11 TRISDbits.RD6 
#define TRIS_BIT_12 TRISDbits.RD7 
#define TRIS_BIT_13 TRISCbits.RC0

//pines DAC 14bits
#define BIT_0  LATEbits.LE0    
#define BIT_1  LATEbits.LE1   
#define BIT_2  LATEbits.LE2   
#define BIT_3  LATDbits.LD0  
#define BIT_4  LATDbits.LD1 
#define BIT_5  LATDbits.LD2 
#define BIT_6  LATDbits.LD3 
#define BIT_7  LATCbits.LC6 
#define BIT_8  LATCbits.LC7
#define BIT_9  LATDbits.LD4 
#define BIT_10 LATDbits.LD5 
#define BIT_11 LATDbits.LD6 
#define BIT_12 LATDbits.LD7 
#define BIT_13 LATCbits.LC0

#define PIN_IN   1
#define PIN_OUT  0

void DAC_Send(unsigned long bits);
void DAC_Init(void);

#endif	/* XC_HEADER_TEMPLATE_H */

