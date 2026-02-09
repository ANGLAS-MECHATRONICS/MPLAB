#ifndef UART_H
#define	UART_H

void UART_Init(uint32_t BAUDRATE);
uint8_t UART_Available(void);
void UART_Write_Chr(char letra);
void UART_Write_Text(char *texto);
uint8_t UART_Read(void);
void UART_Read_String(char* Buf, uint8_t s_buf);
void UART_Read_Substring(char* cp, char* vc, int inc, int fn);
void UART_Read_StringUntil(char stop_c, char* buf, unsigned int st_size);

#endif	/* UART_H */

