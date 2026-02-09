#ifndef KEYPAD_4X5_H
#define	KEYPAD_4X5_H

//DEFINIMOS LOS PINES DE FILAS(OUTPUT)  Y COLUMNAS(INPUT RES PULL-DOWN 10K)
#define F1 LATAbits.LA0
#define F2 LATAbits.LA1
#define F3 LATAbits.LA2
#define F4 LATAbits.LA3
#define C1 PORTAbits.RA4
#define C2 PORTAbits.RA5
#define C3 PORTEbits.RE0
#define C4 PORTEbits.RE1
#define C5 PORTEbits.RE2

uint8_t tecla = 0;
uint8_t contTeclado1 = 0;
uint8_t mem1=0,mem2=0,mem3=0,mem4=0,mem5=0,mem6=0,mem7=0,mem8=0,mem9=0,mem10=0,mem11=0,mem12=0,mem13=0,mem14=0,mem15=0,mem16=0,mem17=0,mem18=0,mem19=0,mem20=0;

void Keypad4x5_Init(void);
uint8_t Keypad4x5(void);
 

#endif	/* KEYPAD_4X5_H */

