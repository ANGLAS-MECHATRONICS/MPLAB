#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "TM74HC595.h"

////////// FUNCION PARA MANDAR LOS 8 MSB - 74595(7SEG)  /////////////////////////////////////////
void datashift(uint8_t valor){
    uint8_t i;
    for(i=0x80;i>0;i=i>>1 ){          //MANDO UNA CADENA DE 8BITS-0X80 o ARMO EL PULSO DE 8 BITS
        if(valor & i) DATA=1;         //CARGO EL DATA EN 1 PARA ARMAR EL PULSO DE BITS
        else          DATA=0;         //CARGO EL DATA EN 0 PARA ARMAR EL PULSO DE BITS
        SH_CP=1;                      //CARGO EN LA MEMORIA DEL 74595 LA TRAMA DE CADA BIT
        SH_CP=0;}}
////////// FUNCION PARA MANDAR LOS 8 LSB - 74595(4DIG) /////////////////////////////////////////
 void dig(uint8_t digito){  
     uint8_t i;
     for(i=0x80;i>0;i=i>>1 ){          //MANDO UNA CADENA DE 8BITS-0X80 16BITS-0X8000
        if(digito & i) DATA=1;         //0X1 - 0X02 - 0X04 - 0X08     
        else           DATA=0;
        SH_CP=1;
        SH_CP=0;}   
    ST_CP=1;                           //MANDO LOS 16BITS 
    ST_CP=0;}

void display(uint8_t number){ //display de anodo comun (logica inversa 0:ON 1:OFF)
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
    
void TM74HC595(uint16_t numero){//muestra el numero en el display
    contDisplay++;
    if(contDisplay==1){
        display(numero/1000);    //digito del millar
        dig(0x08);}
    if(contDisplay==2){
        display((numero/100)%10);//digito de centena
        dig(0x04);}  
    if(contDisplay==3){
        display((numero/10)%10);//digito de decena
        dig(0x02);} 
    if(contDisplay==4){
        display(numero%10);     //digito de unidad
        dig(0x01);}
    //si contDisplay=5 entonces cont=0 ya que (5 % 5)=0 
    //(a % b) el operador "%" devuelve el residuo de dividir "a" entre "b" 
    contDisplay = (contDisplay % 5); 
}

