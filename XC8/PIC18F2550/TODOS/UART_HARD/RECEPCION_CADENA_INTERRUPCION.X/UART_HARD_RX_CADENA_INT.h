#ifndef UART_HARD_RX_CADENA_INT_H
#define	UART_HARD_RX_CADENA_INT_H

void UART_Init(long BAUDRATE);
void UART_Write_Chr(char letra);
void UART_Write_Text(char *texto);
char UART_Read(void);
void Uart_Read_Cadena(char* Buffer, unsigned int tama);
void Uart_Read_Cadena_Hasta(char stop_c, char* buf, unsigned int st_size);

#endif	/* UART_HARD_RX_CADENA_INT_H */

