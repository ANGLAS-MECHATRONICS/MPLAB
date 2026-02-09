#ifndef KEYPAD_4X4_H
#define	KEYPAD_4X4_H

#define N_ROWS    4 //numero de filas
#define N_COLUMNS 4 //numero de columnas

//DEFINIMOS LOS PINES DE FILAS(OUTPUT)  Y COLUMNAS(INPUT RES PULL-DOWN 10K)
#define F1 LATAbits.LA4
#define F2 LATAbits.LA5
#define F3 LATCbits.LC0
#define F4 LATCbits.LC1
#define C1 PORTCbits.RC2
#define C2 PORTCbits.RC4
#define C3 PORTCbits.RC5
#define C4 PORTCbits.RC6

#define TRIS_F1 TRISAbits.RA4
#define TRIS_F2 TRISAbits.RA5
#define TRIS_F3 TRISCbits.RC0
#define TRIS_F4 TRISCbits.RC1
#define TRIS_C1 TRISCbits.RC2
#define TRIS_C2 PORTCbits.RC4
#define TRIS_C3 PORTCbits.RC5
#define TRIS_C4 TRISCbits.RC6

uint8_t matrizTeclas[N_ROWS][N_COLUMNS] = {  {'1','2','3','A'},
                                             {'4','5','6','B'},
                                             {'7','8','9','C'},
                                             {'*','0','#','D'},  };

void Keypad4x4_Init(void);
uint8_t Keypad4x4(void);
 
#endif	/* KEYPAD_4X4_H */

