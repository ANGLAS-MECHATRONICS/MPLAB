// PIC16F887 Configuration Bit Settings

// 'C' source line config statements

// CONFIG1
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSC oscillator: CLKOUT function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = ON       // Brown Out Reset Selection bits (BOR enabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = ON         // Low Voltage Programming Enable bit (RB3/PGM pin has PGM function, low voltage programming enabled)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.
#define _XTAL_FREQ 4000000L

#include <xc.h>

#define stop PORTBbits.RB0
#define play PORTBbits.RB1

#define Display_1 0b00000001                    
#define Display_2 0b00000010                   
#define Display_3 0b00000100                     

int U = 0;                   
int D = 0;                   
int C = 0;  

volatile int numero=0;

void Decodificar_Display(int value)   // Función para decodificar los digitos basado en 7448
{
    PORTC=0;
    switch(value)
    {
         case 0: PORTC=0b00000000;break;//0
         case 1: PORTC=0b00000001;break;//1
         case 2: PORTC=0b00000010;break;//2
         case 3: PORTC=0b00000011;break;//3
         case 4: PORTC=0b00000100;break;//4
         case 5: PORTC=0b00000101;break;//5
         case 6: PORTC=0b00000110;break;//6
         case 7: PORTC=0b00000111;break;//7
         case 8: PORTC=0b00001000;break;//8
         case 9: PORTC=0b00001001;break;//9 
    }
}

void Mostrar_Digitos_Display(int value) // Función para mostrar números en los display de 7 segmentos ánodo común.
{
       C = value/100;
       value = value%100;
       D = value/10;
       U = value%10;
       __delay_ms(50); 
       Decodificar_Display(U);
       PORTD=Display_3;
       __delay_ms(50);
       Decodificar_Display(D);
       PORTD=Display_2;
       __delay_ms(50);
       Decodificar_Display(C);
       PORTD=Display_1;
       __delay_ms(50);
}


void main(void) {
    
    ANSEL = 0;
    ANSELH= 0;   
    TRISB = 0b00000011;
    TRISC = 0;
    TRISD = 0;
    
    PORTB=0;
    PORTC=0;
    PORTD=0;

    INTCON = 0b11011000;

    while (1)
    {     
        if(play==1){           
            Mostrar_Digitos_Display(numero++);           
        }     
    }
}



void __interrupt() boton(void){    //Funcion de interrupcion
    if(stop == 1){
        __delay_ms(10);
        if(stop == 1){
            while(stop == 1){
                C = numero/100;
                numero  = numero%100;
                D = numero/10;
                U = numero%10;
                __delay_ms(50); 
                Decodificar_Display(U);
                PORTD=Display_3;
                __delay_ms(50);
                Decodificar_Display(D);
                PORTD=Display_2;
                __delay_ms(50);
                Decodificar_Display(C);
                PORTD=Display_1;
                __delay_ms(50);
            }
        }
    }
    INTCONbits.INTF = 0;
    INTCONbits.RBIF = 0;
}