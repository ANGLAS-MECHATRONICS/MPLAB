#include <xc.h>
#include "config.h"
#include "ENCODER_ROT.h"

void Encoder_Init(void){
    //TRIS_SW  = PIN_IN; 
    TRIS_DT  = PIN_IN;
    //TRIS_CLK = PIN_IN;
    
    ///// CONFIGURACION PARA PIN RC4 Y RC5 COMO ENTRADAS DIGITALES //////////
    //RC4 y RC5 no necesitan incializar como entradas SOLO DESACTIVAR EL MODULO USB) 
    //TRIS_SW  = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    //TRIS_CLK = PIN_IN;(NO NECESITA ESTA LINEA DE CODIGO)  
    UCONbits.USBEN = 0;  //desabilito  el modulo USB 
    UCFGbits.UTRDIS = 1; //desabilito el tranceptor
    
}
