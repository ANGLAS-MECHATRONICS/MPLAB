#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "ENCODER_ROT.h"

void Encoder_Init(void){
    TRIS_SW  = PIN_IN; 
    //TRIS_DT  = PIN_IN;
    //TRIS_CLK = PIN_IN;
    
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB) 
    //TRIS_DT  = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    //TRIS_CLK = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor   
}

void Encoder_Run(void){
    
    //FUNCION PARA LEER EL ENCODER ROTATIVOS, me base de aqui: https://www.youtube.com/watch?v=6c5nL2tcCs0&t=607s           
    bit_actual = (uint8_t)((DT << 1) | CLK);                  //convierto a 'uint8_t' el valor ya que al compilar me daba un warning "la conversión implícita pierde precisión entera: 'int' a 'uint8_t'"
    bit_armado = (uint8_t)((bit_anterior << 2) | bit_actual); 
    bit_anterior = bit_actual;
        
    //Lectura de encoder rotativo de 20 posiciones   
    if(bit_armado==14) vol+=1;//si giro el encoder en sentido horario aumento el volumen     
    if(bit_armado==4)  vol-=1;//si giro el encoder en sentido antihorario disminuyo el volumen
    
    if(vol<=0) vol=0;  //minimo volumen 0
    if(vol>=30)vol=30;//maximo volumen 30          
}

