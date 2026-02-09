#include <xc.h>
#include "config.h"
#include "UART_HARD_RX_CARACTER_INT.h"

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


