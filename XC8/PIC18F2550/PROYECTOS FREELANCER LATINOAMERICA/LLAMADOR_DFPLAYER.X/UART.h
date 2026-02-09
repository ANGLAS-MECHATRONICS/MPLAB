#ifndef UART_H
#define	UART_H

void UART_Init(uint32_t BAUDRATE);
void UART_Write_Chr(char letra);
void UART_Write_Text(char *texto);
uint8_t UART_Read(void);
void Uart_Read_Cadena(char* Buffer, uint16_t tama);
void Uart_Read_Cadena_Hasta(char stop_c, char* buf, uint16_t st_size);

#endif	/* UART_H */

