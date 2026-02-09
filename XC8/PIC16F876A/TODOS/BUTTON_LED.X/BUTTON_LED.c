/*
 * File:   BUTTON_LED.c
 * Author: PC
 *
 * Created on 8 de abril de 2020, 09:45 AM
 */


// PIC16F876A Configuration Bit Settings

// 'C' source line config statements

// CONFIG
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config BOREN = ON       // Brown-out Reset Enable bit (BOR enabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)

// #pragma config statements should precede project file includes.
// Use project enums instead of #define for ON and OFF.

#include <xc.h>
#define _XTAL_FREQ 20000000
#define led1 PORTAbits.RA1
#define boton1 PORTBbits.RB0


void main(void) {
    
    CMCON = 0X07;
    ADCON1 = 0X07;
    TRISA = 0B00000000;
    TRISB = 0B00000001;
    PORTA = 0;
    PORTB = 0;  
    
    while(1){
        if(boton1){
            __delay_ms(150);
            led1=!led1;}
     
        
    }
}
