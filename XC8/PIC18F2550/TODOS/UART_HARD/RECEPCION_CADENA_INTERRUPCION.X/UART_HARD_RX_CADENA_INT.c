#include <xc.h>
#include "config.h"
#include "UART_HARD_RX_CADENA_INT.h"

void UART_Init(long BAUDRATE){   
    TRISCbits.RC6 = 0;  //TX - SALIDA
    TRISCbits.RC7 = 1;  //RX - ENTRADA
    
    if(_XTAL_FREQ <= 4000000){
        SPBRG = (unsigned char)((_XTAL_FREQ/(16.0*BAUDRATE))-1);//alta velocidad
        TXSTA = 0x24;}
    else{       
        SPBRG = (unsigned char)((_XTAL_FREQ/(64.0*BAUDRATE))-1);//baja velocidad
        TXSTA = 0x20;}
    
    RCSTA = 0x90;  
    RCIE   = 1;    //habilitar la interrupcion por recepcion de datos
}

void UART_Write_Chr(char letra){  
    while(TXSTAbits.TRMT==0); //TRMT=0(buffer lleno)   TRMT=1(buffer vacio)
    TXREG = letra;
    
}

void UART_Write_Text(char *texto){  
    while(*texto != '\0') UART_Write_Chr(*texto++);      
}

char UART_Read(void){ 
    while (RCIF==0);      //espera mientras no llega ningun dato    
    if(RCSTAbits.OERR==1){//si hubo error, reinicia la comunicacion       
        CREN = 0;
        NOP();
        CREN = 1;
        return (char) RCREG;
    }else{
        return (char) RCREG;
    }  
}

void Uart_Read_Cadena(char* Buffer, unsigned int tama){
    unsigned int con_t=0;
    while(*(Buffer-1) != '\n'){     // Mientras no llegue el caracter deseado
        con_t++;
        *Buffer++=UART_Read();      // Sigue almacenando en el buffer
        if(con_t>=tama) break;
    }
    *--Buffer=0;                  // Coloca un cero al final para que sea una cadena
}

void Uart_Read_Cadena_Hasta(char stop_c, char* buf, unsigned int st_size){
    unsigned int rx_cont=0;
    while(*(buf-1)!= stop_c)      // Mientras no llegue el caracter deseado
    {
        rx_cont++;
        *buf++=UART_Read();         // Sigue almacenando en el buffer
        if(rx_cont>=st_size) break;
    }
    *--buf=0;                     // Coloca un cero al final para que sea una cadena
}

