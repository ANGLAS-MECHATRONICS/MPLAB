/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 8 de junio de 2021, 04:57 PM
 */


#include <xc.h>
#include "config.h"
#include "MAX7219_LIB.h"
 
char c1=8;

void __interrupt() nombre(){
    if(INTCONbits.INT0IF){      
        if(c1==8)c1=8;
        else c1++; 
        INTCONbits.INT0IF=0;
    }
    
    if(INTCON3bits.INT1IF){      
        if(c1==2)c1=2;
        else c1--; 
        INTCON3bits.INT1IF=0;
    }    
    
}

void Interrupciones_Init(){
    INTCONbits.GIE = 1;      //habilito las interrupciones globales
    
    INTCONbits.INT0IF  = 0;   //clareo la bandera RB0/INT0
    INTCON3bits.INT1IF = 0;   //clareo la bandera RB1/INT1
    
    INTCONbits.INT0IE  = 1;   //habilito el pin RB0/INT0 para interrupcion
    INTCON3bits.INT1IE = 1;   //habilito el pin RB1/INT1 para interrupcion
    
    //el pull-up se apaga automaticamente cuando se configura el pin del PORTB como salida
    INTCON2bits.nRBPU   = 0; //habilito las resistencias pull-up del PORTB
    INTCON2bits.INTEDG0 = 0; // RB0/INT0 interrupcion por flaco de bajada
    INTCON2bits.INTEDG1 = 0; // RB1/INT1 interrupcion por flaco de bajada
    
}

char L1[8] = {   
    0b00000000, //0
    0b00000000, //1
    0b00000000, //2
    0b00000000, //3
    0b00000000, //4
    0b00000000, //5
    0b11000000, //6
    0b01100000};//7

char L2[8] = {   
    0b00000000, //0
    0b00000000, //1
    0b00000000, //2
    0b00000000, //3
    0b00000000, //4
    0b00000000, //5
    0b11000000, //6
    0b01100000};//7

int L3[8][16] = {   
    {1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0}, //0
    {0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0} //0
};


void main(void) {
    ADCON1 = 0x0F;         //PUERTO A TODO COMO I/O
    Interrupciones_Init();
    //OSCCON = 0x72;        //oscilador interno a 8Mhz
    TRISB = 0b00000111;  // RB0/INT0, RB1/INT1, RB2/INT2 entradas
    TRISC = 0;
    LATC=0;
    MAX7219_Init();
    MAX7219_Clear_All();
    __delay_ms(300);
    
    while(1){
        

         
        MATRIZ_Write(1);
        MAX7219_Tx(8,L3[1][0],1);
        MAX7219_Tx(7,L3[1][1],1);
        MATRIZ_Write_End(1);
        
        MATRIZ_Write(2);
        MAX7219_Tx(8,L3[2][1],2);
        MAX7219_Tx(7,L3[1][1],2);
        MATRIZ_Write_End(2);
        
        __delay_ms(1000);
        MAX7219_Clear_All();
        __delay_ms(500);    
        
        /*for(int j=0;j<=5;j++){
            MAX7219_Tx(c1,(L1[7]>>j),2);
            MAX7219_Tx(c1-1,(L1[6]>>j),2);
            MATRIZ_Write_End(2); 
            __delay_ms(500);
            MAX7219_Clear_All();}  
        MATRIZ_Write(1);
        for(int j=2;j>=0;j--){
            MAX7219_Tx(c1  ,(L2[7]<<j),1);
            MAX7219_Tx(c1-1,(L2[6]<<j),1);
            MATRIZ_Write_End(1); 
            __delay_ms(500);
            MAX7219_Clear_All();}*/      
        
        //////////  MATRIZ 1  //////////////////////////////////////////////
        //for(int i=0;i<=5;i++){
        
        ///// DESPLAZAMIENTO HORIZONTAL ////////////
        /*MATRIZ_Write(1);
        
        for(int j=8;j>1;j--){
            MAX7219_Tx(j-0,L1[7],1);
            MAX7219_Tx(j-1,L1[6],1);   
            MATRIZ_Write_End(1); 
            __delay_ms(1000);
            MAX7219_Clear_All();
        }*/
        ///// DESPLAZAMIENTO VERTICAL ////////////
        /*MATRIZ_Write(2);
        
        for(int j=0;j<=8;j++){
            MAX7219_Tx(c1,(L1[7]>>j),2);
            MAX7219_Tx(c1-1,(L1[6]>>j),2);
            MATRIZ_Write_End(2); 
            __delay_ms(250);
            MAX7219_Clear_All();
        } */
        
        /*for(int j=0;j<=5;j++){
            MAX7219_Tx(c1,(L1[7]>>j),1);
            MAX7219_Tx(c1-1,(L1[6]>>j),1);   
            MATRIZ_Write_End(2); 
            __delay_ms(250);
            MAX7219_Clear_All();
        }   */     
        /*MATRIZ_Write(1);
        for(int j=1;j<=8;j++){
            MAX7219_Tx(j-1,L1[j-1],1);}     
        MATRIZ_Write_End(1);
        
        __delay_ms(1000);
        MAX7219_Clear_All();

        //////////  MATRIZ 2  //////////////////////////////////////////////
        MATRIZ_Write(2);
        for(int j=1;j<=8;j++){
            MAX7219_Tx(j,L2[j-1],2);} 
        MATRIZ_Write_End(2);

        //////////  MATRIZ 3  //////////////////////////////////////////////
        MATRIZ_Write(3);  
        for(int j=1;j<=8;j++){
            MAX7219_Tx(j,L3[j-1],3);}  
        MATRIZ_Write_End(3);
        
        //////////  MATRIZ 4  //////////////////////////////////////////////
        MATRIZ_Write(4);  
        for(int j=1;j<=8;j++){
            MAX7219_Tx(j,L4[j-1],4);} 
        MATRIZ_Write_End(4);
        
        __delay_ms(1000);
        MAX7219_Clear_All();
        __delay_ms(1000); */     
    }
    return;
}

