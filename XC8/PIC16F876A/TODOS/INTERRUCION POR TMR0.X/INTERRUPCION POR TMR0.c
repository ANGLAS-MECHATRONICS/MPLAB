#include "conf.h"

#define led1 PORTBbits.RB0
#define led2 PORTBbits.RB1

int cont=0;

void __interrupt() my_isr(void){    //Funcion de interrupcion
    if(INTCONbits.TMR0IF==1){       //Bandera de interrupcion por desbordamiento de TMR0, si = 1 -> se desbordo y genera la interrucion      
        cont++;        
        if(cont==76){
            led1 = !led1;
            cont=0;}
        TMR0=128;
        INTCONbits.TMR0IF=0;        //clareamos el TMR0 
    }
}

void main(){
    
    CMCON = 0X07;                   // desactivo comparadores
    ADCON1 = 0X07;                  //puerta a como digital i/o
    TRISB=0;
    PORTB=0;
       
    INTCONbits.GIE    = 1;          //habilito todas las interrupciones
    INTCONbits.PEIE   = 0;          //deshabilita todas las interrupciones por perifericos internos ejem adc,usart,etc
    INTCONbits.TMR0IE = 1;          //habilito la interrupcion por desbordamiento del TMR0
    INTCONbits.TMR0IF = 0;          //limpio la bandera del TMR0
    
    OPTION_REGbits.T0CS = 0; //usa la fuente de reloj interno y funciona como temporizador
    OPTION_REGbits.PSA  = 0; //prescaler asignado al TMR0
    OPTION_REGbits.PS2  = 1; //prescale de 256
    OPTION_REGbits.PS1  = 1;
    OPTION_REGbits.PS0  = 1;
    
    TMR0=128;
    
    while(1){
        
        led2=!led2;
        __delay_ms(150);
        
        

        
        
    }
}