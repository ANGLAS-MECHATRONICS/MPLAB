#include <xc.h>
#include "config.h"
#include "SPI_SOFT_LIB.h"
#include "MAX7219_LIB.h"

//// FUNCION PARA MANDAR UN DATO DE 16BITS AL MAX7219 ///////////////////////////////////////////
void MAX7219_Tx(char dir, char dato, char matrices){
    SS = 0;  //ponemos el chip select a cero para comunicar un dato
    SPI_SOFT_TX(dir);
    SPI_SOFT_TX(dato); 
    while(--matrices){MAX7219_No_Op();} // es lo mismo que el switch, con menos instrucciones
    /*switch(matrices){
        case 1: break;
        case 2: MAX7219_No_Op();break;
        case 3: MAX7219_No_Op();MAX7219_No_Op();break;
        case 4: MAX7219_No_Op();MAX7219_No_Op();MAX7219_No_Op();break;}*/
    SS = 1; //termina la comunicacion
}
//// FUNCION NO OPERACION ///////////////////////////////////////////
void MAX7219_No_Op(void){
    SPI_SOFT_TX(NO_OPERACION);
    SPI_SOFT_TX(0x00); //da lo mismo el valor q mandamos porq no hacemos nada(no tiene operaciones)
}
//// FUNCION PARA INCIALIZAR LAS MATRICES ///////////////////////////////////////////
void MAX7219_Init(){//solo es necesario configurar la matriz 1 al iniciar el programa
    SPI_SOFT_INIT();
    MAX7219_Tx(DECODE_MODE,NO_DECODE,1); //no decodificar porq no trabajaremos con disp_7_segme
    MAX7219_Tx(SCAN_LIMIT,SCAN_7,1);     //trabajar todos los digitos para las 8 columnas
    MAX7219_Tx(INTENSITY,DUTY_1_32,1);  //intensidad al 50% de los leds aprox.
    MAX7219_Tx(SHUTDOWN,ON,1); //trabaja modo normal
    MAX7219_Tx(DISPLAY_TEST,NORMAL_OPERATION_D,1);//      
}

//void MATRIZ_ON(char nMatriz){MAX7219_Tx(SHUTDOWN,ON,nMatriz);}
//void MATRIZ_OFF(char nMatriz){MAX7219_Tx(SHUTDOWN,OFF,nMatriz);}
void MATRIZ_Brillo(char nMatriz,char brillo){MAX7219_Tx(INTENSITY,brillo,nMatriz);}

//// FUNCION PARA LIMPIAR TODAS LAS MATRICES //////////////////////////////////////////////
void MAX7219_Clear_All(){
    for(int i=1;i<=4;i++){
        for(int j=1;j<=8;j++){MAX7219_Tx(j,0b00000000,i);}
    }
}

void MATRIZ_Clear(char matriz){
     for(int j=1;j<=8;j++){
         MAX7219_Tx(j,0b00000000,matriz);
     }
}

void MATRIZ_Write(char nMatriz){//si escribo la matriz 1 apago m2 m3 m4 y asi...
    char modo; //modo normal=1, modo apagado=0
    //es lo mismo que el switch pero con menos instrucciones
    for(int j=0;j<4;j++){             
        modo = ( (1<<j) & (0x0F >> (4-nMatriz) ) )?1:0;//operador ternario condicional?TRUE:FALSE;   
        MAX7219_Tx(SHUTDOWN,modo,j+1);
    }
    /*switch(nMatriz){
        case 1: MATRIZ_ON(1);MATRIZ_OFF(2);MATRIZ_OFF(3);MATRIZ_OFF(4);break;
        case 2: MATRIZ_ON(1);MATRIZ_ON (2);MATRIZ_OFF(3);MATRIZ_OFF(4);break;
        case 3: MATRIZ_ON(1);MATRIZ_ON (2);MATRIZ_ON (3);MATRIZ_OFF(4);break;
        case 4: MATRIZ_ON(1);MATRIZ_ON (2);MATRIZ_ON (3);MATRIZ_ON (4);break;
    } */ 
}


void MATRIZ_Write_End(char nMatriz){
    /*switch(nMatriz){
        case 1: MATRIZ_Clear(2);MATRIZ_Clear(3);MATRIZ_Clear(4);break;
        case 2: MATRIZ_Clear(3);MATRIZ_Clear(4);break;
        case 3: MATRIZ_Clear(4);break;      
        case 4: ;break;
        //case 4: MATRIZ_Clear(1);break;     
   }*/
    //lo mismo que el switch, con menos instrucciones   
    for(int i=1;i<=4-nMatriz;i++){          
        for(int j=1;j<=8;j++){
            MAX7219_Tx(j,0b00000000,i+nMatriz);}
    } 
    
    
}

void MATRIZ_Mandar(char dir,char dato,char nMatriz){
     MATRIZ_Write(nMatriz);
     MAX7219_Tx(dir,dato,nMatriz); 
     MATRIZ_Write_End(nMatriz);
}

     