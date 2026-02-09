#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "KEYPAD_4X5.h"

void Keypad4x5_Init(void){
    //Filas como salidas
    TRISAbits.RA0 = 0;//F1
    TRISAbits.RA1 = 0;//F2
    TRISAbits.RA2 = 0;//F3
    TRISAbits.RA3 = 0;//F4
    //Columnas como entradas 
    TRISAbits.RA4 = 1;//C1
    TRISAbits.RA5 = 1;//C2
    TRISEbits.RE0 = 1;//C3
    TRISEbits.RE1 = 1;//C4   
    TRISEbits.RE2 = 1;//C5   
}

uint8_t Keypad4x5(void){  //FUNCION DE MULTIPLEXAXION
       contTeclado1++;
       //__delay_us(3000); //puede ser necesario en la multiplexacion del teclado
       if(contTeclado1 == 1){F1 = 1;F2 = 0;F3 = 0;F4 = 0;}
       if(contTeclado1 == 2){F1 = 0;F2 = 1;F3 = 0;F4 = 0;}
       if(contTeclado1 == 3){F1 = 0;F2 = 0;F3 = 1;F4 = 0;}
       if(contTeclado1 == 4){F1 = 0;F2 = 0;F3 = 0;F4 = 1;}
       if(contTeclado1 > 4){contTeclado1 = 0;}
       
       if(contTeclado1 == 1){
          if(C1 == 1 && mem1 == 0){mem1 = 1;}
          if(C1 == 0 && mem1 == 1){mem1 = 0; tecla = 1;}

          if(C2 == 1 && mem2 == 0){mem2 = 1;}
          if(C2 == 0 && mem2 == 1){mem2 = 0; tecla = 2;}

          if(C3 == 1 && mem3 == 0){mem3 = 1;}
          if(C3 == 0 && mem3 == 1){mem3 = 0; tecla = 3;}

          if(C4 == 1 && mem4 == 0){mem4 = 1;}
          if(C4 == 0 && mem4 == 1){mem4 = 0; tecla = 4;} 
          
          if(C5 == 1 && mem5 == 0){mem5 = 1;}
          if(C5 == 0 && mem5 == 1){mem5 = 0; tecla = 5;}            
       }
       
       if(contTeclado1 == 2){
          if(C1 == 1 && mem6 == 0){mem6 = 1;}
          if(C1 == 0 && mem6 == 1){mem6 = 0; tecla = 6;}

          if(C2 == 1 && mem7 == 0){mem7 = 1;}
          if(C2 == 0 && mem7 == 1){mem7 = 0; tecla = 7;}

          if(C3 == 1 && mem8 == 0){mem8 = 1;}
          if(C3 == 0 && mem8 == 1){mem8 = 0; tecla = 8;}

          if(C4 == 1 && mem9 == 0){mem9 = 1;}
          if(C4 == 0 && mem9 == 1){mem9 = 0; tecla = 9;} 
          
          if(C5 == 1 && mem10 == 0){mem10 = 1;}
          if(C5 == 0 && mem10 == 1){mem10 = 0; tecla = 10;}           
       } 
       
       if(contTeclado1 == 3){
          if(C1 == 1 && mem11 == 0){mem11 = 1;}
          if(C1 == 0 && mem11 == 1){mem11 = 0; tecla = 11;}

          if(C2 == 1 && mem12 == 0){mem12 = 1;}
          if(C2 == 0 && mem12 == 1){mem12 = 0; tecla = 12;}

          if(C3 == 1 && mem13 == 0){mem13 = 1;}
          if(C3 == 0 && mem13 == 1){mem13 = 0; tecla = 13;}

          if(C4 == 1 && mem14 == 0){mem14 = 1;}
          if(C4 == 0 && mem14 == 1){mem14 = 0; tecla = 14;} 
          
          if(C5 == 1 && mem15 == 0){mem15 = 1;}
          if(C5 == 0 && mem15 == 1){mem15 = 0; tecla = 15;}           
       }   
       ////////////////////////////////////////////
       if(contTeclado1 == 4){
          if(C1 == 1 && mem16 == 0){mem16 = 1;}
          if(C1 == 0 && mem16 == 1){mem16 = 0; tecla = 16;}

          if(C2 == 1 && mem17 == 0){mem17 = 1;}
          if(C2 == 0 && mem17 == 1){mem17 = 0; tecla = 17;}

          if(C3 == 1 && mem18 == 0){mem18 = 1;}
          if(C3 == 0 && mem18 == 1){mem18 = 0; tecla = 18;} 

          if(C4 == 1 && mem19 == 0){mem19 = 1;}
          if(C4 == 0 && mem19 == 1){mem19 = 0; tecla = 19;}  
          
          if(C5 == 1 && mem20 == 0){mem20 = 1;}
          if(C5 == 0 && mem20 == 1){mem20 = 0; tecla = 20;}           
        } 
       return tecla;
}
