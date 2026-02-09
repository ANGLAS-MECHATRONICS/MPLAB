#ifndef UART_HARD_RX_CARACTER_INT_H
#define	UART_HARD_RX_CARACTER_INT_H

void UART_Init(long BAUDRATE);
void UART_Write_Chr(char letra);
void UART_Write_Text(char *texto);
char UART_Read(void);

#endif	/* UART_HARD_RX_CARACTER_INT_H */

