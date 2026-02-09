#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "KEYPAD_4X4.h"

void Keypad4x4_Init(void){
    //Filas como salidas
    TRIS_F1 = 0;//F1
    TRIS_F2 = 0;//F2
    TRIS_F3 = 0;//F3
    TRIS_F4 = 0;//F4
    //Columnas como entradas 
    TRIS_C1 = 1;//C1
    TRIS_C2 = 1;//C2
    TRIS_C3 = 1;//C3
    TRIS_C4 = 1;//C4   
    
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB)  
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
}

uint8_t Keypad4x4(void){  //FUNCION DE MULTIPLEXAXION
    uint8_t tecla=0;
    static uint8_t contTeclado1 = 0;
    static uint8_t m1=0,m2=0,m3=0,m4=0,m5=0,m6=0,m7=0,m8=0,m9=0,m10=0,m11=0,m12=0,m13=0,m14=0,m15=0,m16=0;

    int8_t ROW=-1;//inicializo con ese valor para que mientras no se presione nada, no devuleva nada el teclado
    int8_t COL=-1;
    contTeclado1++;
    //__delay_us(3000); //puede ser necesario en la multiplexacion del teclado
    if(contTeclado1 == 1){F1 = 0;F2 = 1;F3 = 1;F4 = 1;}
    if(contTeclado1 == 2){F1 = 1;F2 = 0;F3 = 1;F4 = 1;}
    if(contTeclado1 == 3){F1 = 1;F2 = 1;F3 = 0;F4 = 1;}
    if(contTeclado1 == 4){F1 = 1;F2 = 1;F3 = 1;F4 = 0;}
    if(contTeclado1 > N_ROWS){contTeclado1 = 0;}

    if(contTeclado1 == 1){       
        if(!C1 && !m1){m1 = 1;}
        if( C1 &&  m1){m1 = 0; ROW=N_ROWS-4; COL=N_COLUMNS-4;}//1

        if(!C2 && !m2){m2 = 1;}
        if( C2 &&  m2){m2 = 0; ROW=N_ROWS-4; COL=N_COLUMNS-3;}//2

        if(!C3 && !m3){m3 = 1;}
        if( C3 &&  m3){m3 = 0; ROW=N_ROWS-4; COL=N_COLUMNS-2;}//3

        if(!C4 && !m4){m4 = 1;}
        if( C4 &&  m4){m4 = 0; ROW=N_ROWS-4; COL=N_COLUMNS-1;}//A      
    }

    if(contTeclado1 == 2){
        if(!C1 && !m5){m5 = 1;}
        if( C1 &&  m5){m5 = 0; ROW=N_ROWS-3; COL=N_COLUMNS-4;}

        if(!C2 && !m6){m6 = 1;}
        if( C2 &&  m6){m6 = 0; ROW=N_ROWS-3; COL=N_COLUMNS-3;}

        if(!C3 && !m7){m7 = 1;}
        if( C3 &&  m7){m7 = 0; ROW=N_ROWS-3; COL=N_COLUMNS-2;}

        if(!C4 && !m8){m8 = 1;}
        if( C4 &&  m8){m8 = 0; ROW=N_ROWS-3; COL=N_COLUMNS-1;}  
    } 

    if(contTeclado1 == 3){
        if(!C1 && !m9){m9 = 1;}
        if( C1 &&  m9){m9 = 0;   ROW=N_ROWS-2; COL=N_COLUMNS-4;}

        if(!C2 && !m10){m10 = 1;}
        if( C2 &&  m10){m10 = 0; ROW=N_ROWS-2; COL=N_COLUMNS-3;}

        if(!C3 && !m11){m11 = 1;}
        if( C3 &&  m11){m11 = 0; ROW=N_ROWS-2; COL=N_COLUMNS-2;}

        if(!C4 && !m12){m12 = 1;}
        if( C4 &&  m12){m12 = 0; ROW=N_ROWS-2; COL=N_COLUMNS-1;} 
    }   
    
    if(contTeclado1 == 4){
        if(!C1 && !m13){m13 = 1;}
        if( C1 &&  m13){m13 = 0; ROW=N_ROWS-1; COL=N_COLUMNS-4;}

        if(!C2 && !m14){m14 = 1;}
        if( C2 &&  m14){m14 = 0; ROW=N_ROWS-1; COL=N_COLUMNS-3;}

        if(!C3 && !m15){m15 = 1;}
        if( C3 &&  m15){m15 = 0; ROW=N_ROWS-1; COL=N_COLUMNS-2;} 

        if(!C4 && !m16){m16 = 1;}
        if( C4 &&  m16){m16 = 0; ROW=N_ROWS-1; COL=N_COLUMNS-1;}   
     } 
    //Condicion para devolver cero(0) cuando no se presiona nada
    if(ROW>=0 && COL>=0){
       tecla = matrizTeclas[ROW][COL]; 
    }else{
       tecla = 0;
    }  
    return tecla;
}