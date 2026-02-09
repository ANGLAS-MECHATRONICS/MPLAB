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

short cont1=0;
int numero=9994;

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
    //__delay_us(800);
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
    cont1 = (cont1 % 4);
}

void main(void) {
    CMCON = 0X07;            //apago comparadores    
    ADCON1 = 0b1110;           //todos los pines del puerto A como I/0  
    TRISA = 0b00000000;
    TRISB = 0b00000011;
    TRISC = 0b00000000;
    PORTA = 0;
    PORTB = 0;
    PORTC = 0;
    short mem1=0;
    short mem2=0;
  

    
    while(1){
        display_1();
        
        if(boton1  && !mem1 ){
           mem1 = 1;}
        if(!boton1 &&  mem1){
           numero++;
           mem1 = 0;}
        
        if(boton2  && !mem2 ){
           mem2 = 1;}
        if(!boton2 &&  mem2){
           numero--;
           mem2 = 0;}        
 
        if(numero==10000) numero=0;
        if(numero==-1) numero=9999;
       
            
    }
    
   
}
