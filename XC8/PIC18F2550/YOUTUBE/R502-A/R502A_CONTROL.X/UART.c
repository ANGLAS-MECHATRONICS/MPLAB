#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "UART.h"

void UART_Init(uint32_t BAUDRATE){   
    TRISCbits.RC6 = 0;  //TX - SALIDA
    TRISCbits.RC7 = 1;  //RX - ENTRADA
    
    if(_XTAL_FREQ >= 4000000L){
        SPBRG = (uint8_t)((_XTAL_FREQ/(16.0*BAUDRATE))-1);//alta velocidad
        TXSTA = 0x24;}
    else{       
        SPBRG = (uint8_t)((_XTAL_FREQ/(64.0*BAUDRATE))-1);//baja velocidad
        TXSTA = 0x20;}
    
    RCSTA = 0x90;  
    RCIE   = 1;    //habilitar la interrupcion por recepcion de datos
}

uint8_t UART_Available(void){  // Funcion de verificacion si ha recibido datos
    return PIR1bits.RCIF ? 1 : 0;
}

void UART_Write_Chr(char letra){  
    while(TXSTAbits.TRMT==0); //TRMT=0(buffer lleno)   TRMT=1(buffer vacio)
    TXREG = letra;   
}

void UART_Write_Text(char *texto){  
    while(*texto != '\0') UART_Write_Chr(*texto++);      
}

uint8_t UART_Read(void){ 
    while(RCIF==0);       //espera mientras no llega ningun dato    
    if(RCSTAbits.OERR==1){//si hubo error, reinicia la comunicacion       
        CREN = 0;
        NOP();
        CREN = 1;       
    }
    //RCIF=0; no es necesario clarear este bit ya que lo hace automaticamente (se clarea cuando se lee RCREG)          
    return (uint8_t)RCREG;
}

void UART_Read_String(char* Buf, uint8_t s_buf){
    uint8_t cont_buf = 0;
    uint8_t c;
    do
    {
        c = UART_Read();       
        Buf[cont_buf++] = c;  // Sigue almacenando en el buffer      
        if(cont_buf >= s_buf) break;
    }while(c != '\n');  // Mientras no llegue el caracter deseado
    Buf[cont_buf-2] = '\0'; // Coloca un cero al final para que sea una cadena
    cont_buf = 0;
}

// Funcion para descomponer cadenas de caracteres
void UART_Read_Substring(char* cp, char* vc, int inc, int fn){
    int pt = 0;
    for(int lt=inc; lt<=fn; lt++)
    {
        vc[pt] = cp[lt];
        pt++;
    }
    vc[pt] = '\0';
    pt = 0;
}

// Funcion para descomponer cadenas de caracteres, bit stop
void UART_Read_StringUntil(char stop_c, char* buf, unsigned int st_size){
    unsigned int rx_cont = 0;
    while(*(buf-1) != stop_c)
    {
        rx_cont++;
        *buf++ = UART_Read();
        if(rx_cont >= st_size) break;
    }
    *--buf = 0;
}