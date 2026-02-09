/*
 * File:   DISPLAY_74595_PRUEBA1.c
 * Author: PC
 *
 * Created on 20 de abril de 2020, 02:21 PM
 */

#include "conf.h"

#define SH_CP PORTCbits.RC4 //SCLK O RELOJ
#define ST_CP PORTCbits.RC5 //RCLK O LATCH
#define DATA  PORTCbits.RC6 //DIO 

#define boton1 PORTBbits.RB0 
#define boton2 PORTBbits.RB1
#define led1   PORTBbits.RB2

short cont1=0;
int numero=0;
unsigned long millis_count=0,t1=0;


////////// FUNCION PARA MANDAR LOS 8 MSB - 74595(7SEG)  /////////////////////////////////////////
void datashift(unsigned short valor){
    unsigned short i;
    for(i = 0x80;i;i=i>>1 ){          //MANDO UNA CADENA DE 8BITS-0X80 o ARMO EL PULSO DE 8 BITS
        if(valor & i) DATA=1;         //CARGO EL DATA EN 1 PARA ARMAR EL PULSO DE BITS
        else          DATA=0;         //CARGO EL DATA EN 0 PARA ARMAR EL PULSO DE BITS
        SH_CP=1;                      //CARGO EN LA MEMORIA DEL 74595 LA TRAMA DE CADA BIT
        SH_CP=0;}}
////////// FUNCION PARA MANDAR LOS 8 LSB - 74595(4DIG) /////////////////////////////////////////
 void dig(unsigned short digito){  
     unsigned short i;
     for(i = 0x80;i;i=i>>1 ){          //MANDO UNA CADENA DE 8BITS-0X80 16BITS-0X8000
        if(digito & i) DATA=1;         //0X1 - 0X02 - 0X04 - 0X08     
        else           DATA=0;
        SH_CP=1;
        SH_CP=0;}   
    ST_CP=1;                           //MANDO LOS 16BITS 
    ST_CP=0;}

void disp(unsigned short number){
    switch(number){
        case 0: datashift(0xC0);break;  //0
        case 1: datashift(0xF9);break;  //1
        case 2: datashift(0xA4);break;  //2
        case 3: datashift(0xB0);break;  //3
        case 4: datashift(0x99);break;  //4
        case 5: datashift(0x92);break;  //5
        case 6: datashift(0x82);break;  //6
        case 7: datashift(0xF8);break;  //7
        case 8: datashift(0x80);break;  //8
        case 9: datashift(0x90);break;}}  //9       
    
void display_1(){
    cont1++;
    if(cont1==1){
        disp(numero/1000);
        dig(0X08);}
    if(cont1==2){
        disp((numero/100)%10);
        dig(0X04);}  
    if(cont1==3){
        disp((numero/10)%10);
        dig(0X02);} 
    if(cont1==4){
        disp(numero%10);
        dig(0X01);} 
    cont1 = (cont1 % 5);
}

//////////////////////////////FUNCION MILLIS CON INTERRUPCION Y TMR0 ////////////////////////////////////////
void InitTimer0(){
   //CONFIGURACION INTERRUPCION POR DESBORDAMIENTO DE TMR0 ///////////////////////
    OPTION_REGbits.T0CS = 0; //usa la fuente de reloj interno y funciona como temporizador
    OPTION_REGbits.PSA  = 0; //prescaler asignado al TMR0
    OPTION_REGbits.PS2  = 1; //prescale de 32 --> 256*2*(4/20000000)=102uS
    OPTION_REGbits.PS1  = 0; //cada 102uS el TMR0 se desborda y realiza la interrupcion
    OPTION_REGbits.PS0  = 0;
    TMR0=100;
    INTCONbits.GIE    = 1;          //habilito todas las interrupciones
    INTCONbits.PEIE   = 0;          //deshabilita todas las interrupciones por perifericos internos ejem adc,usart,etc
    INTCONbits.TMR0IE = 1;          //habilito la interrupcion por desbordamiento del TMR0
    INTCONbits.TMR0IF = 0;}          //limpio la bandera del TMR0
    

void __interrupt() my_isr(void){    //Funcion de interrupcion
    if(INTCONbits.TMR0IF==1){       //Bandera de interrupcion por desbordamiento de TMR0, si = 1 -> se desbordo y genera la interrucion            
        INTCONbits.TMR0IF=0;
        TMR0=100;
        display_1();
        millis_count++;
        }        //clareamos el TMR0    
}

unsigned long millis(){
    return(millis_count);
}
///////////////////////////////////////END MILLIS////////////////////////////////////////////////////////////
void main(void) {
    CMCON = 0X07;            //apago comparadores    
    ADCON1 = 0b1110;           //todos los pines del puerto A como I/0  
    TRISA = 0b00000000;
    TRISB = 0b00000011;
    TRISC = 0b00000000;
    PORTA = 0;
    PORTB = 0;
    PORTC = 0;
    
    InitTimer0();
    
    t1=millis();
    
    short mem=0;
    
    while(1){
        
        if(millis() - t1 >= 100){         
            led1 = !led1;
            t1=millis();}
        
        
        if(boton1 && !mem){
            mem=1;}
        if(!boton1 && mem){
            mem=0;
            numero++;}
              
    }
    
   
}

