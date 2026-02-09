#ifndef KEYPAD_4X4_H
#define	KEYPAD_4X4_H

#define N_ROWS    4 //numero de filas
#define N_COLUMNS 4 //numero de columnas

//DEFINIMOS LOS PINES DE FILAS(OUTPUT)  Y COLUMNAS(INPUT RES PULL-DOWN 10K)
#define F1 LATAbits.LA0
#define F2 LATAbits.LA1
#define F3 LATAbits.LA2
#define F4 LATAbits.LA3
#define C1 PORTAbits.RA4
#define C2 PORTAbits.RA5
#define C3 PORTCbits.RC1
#define C4 PORTCbits.RC2

#define TRIS_F1 TRISAbits.RA0
#define TRIS_F2 TRISAbits.RA1
#define TRIS_F3 TRISAbits.RA2
#define TRIS_F4 TRISAbits.RA3
#define TRIS_C1 TRISAbits.RA4
#define TRIS_C2 TRISAbits.RA5
#define TRIS_C3 TRISCbits.RC1
#define TRIS_C4 TRISCbits.RC2

uint8_t matrizTeclas[N_ROWS][N_COLUMNS] = {  {'1','2','3','A'},
                                             {'4','5','6','B'},
                                             {'7','8','9','C'},
                                             {'*','0','#','D'},  };

void Keypad4x4_Init(void);
uint8_t Keypad4x4(void);
 
#endif	/* KEYPAD_4X4_H */

