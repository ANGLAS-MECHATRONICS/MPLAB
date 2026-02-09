#include <xc.h>
#include "config.h"
#include "DAC_14BITS.h"

void DAC_Init(void){ 
    //Declaro todos estos pines como salida
    TRIS_BIT_0  = PIN_OUT;    
    TRIS_BIT_1  = PIN_OUT;   
    TRIS_BIT_2  = PIN_OUT; 
    TRIS_BIT_3  = PIN_OUT;   
    TRIS_BIT_4  = PIN_OUT; 
    TRIS_BIT_5  = PIN_OUT; 
    TRIS_BIT_6  = PIN_OUT; 
    TRIS_BIT_7  = PIN_OUT; 
    TRIS_BIT_8  = PIN_OUT; 
    TRIS_BIT_9  = PIN_OUT; 
    TRIS_BIT_10 = PIN_OUT; 
    TRIS_BIT_11 = PIN_OUT; 
    TRIS_BIT_12 = PIN_OUT; 
    TRIS_BIT_13 = PIN_OUT; 
}
// El funcionamiento de un dac R2R o escalera de resistencias lo explica muy bien en este video: https://www.youtube.com/watch?v=H9706TOikrU
// Las funciones "(bits & (1 << 0)) >> 0" esta explicado en "GLCD128x64_ST7920.c"
void DAC_Send(unsigned long bits){      
    BIT_0 = (bits & (1 << 0)) >> 0;
    BIT_1 = (bits & (1 << 1)) >> 1;
    BIT_2 = (bits & (1 << 2)) >> 2;
    BIT_3 = (bits & (1 << 3)) >> 3;
    BIT_4 = (bits & (1 << 4)) >> 4;
    BIT_5 = (bits & (1 << 5)) >> 5;
    BIT_6 = (bits & (1 << 6)) >> 6;
    BIT_7 = (bits & (1 << 7)) >> 7;
    BIT_8 = (bits & (1 << 8)) >> 8;
    BIT_9 = (bits & (1 << 9)) >> 9;
    BIT_10 = (bits & (1 << 10)) >> 10;
    BIT_11 = (bits & (1 << 11)) >> 11;
    BIT_12 = (bits & (1 << 12)) >> 12;
    BIT_13 = (bits & (1 << 13)) >> 13;
}