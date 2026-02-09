#include <xc.h>
#include "config.h"
#include "HX711.h"

void HX711_Init(void){
    TRIS_DT1 = PIN_IN;
    TRIS_SCK = PIN_OUT;
    SCK = 0;   // inicia el cero segun datasheet
}

char HX711_Pulso(void){
    char bitt;
    SCK = 1;
    //__delay_us(1);
    bitt = DT1; //leo el dato
    SCK = 0;
    //__delay_us(1);
    return bitt;   
}

signed long HX711_Read(char ganancia){
    signed int  cont;
    signed long dato=0;
    while(dato==1); //mientras esta leyendo
    for(cont=23;cont>=0;cont--){    
        if(HX711_Pulso()==1){
            dato = dato +(1L<<cont);
        }
    }//end for
    //__delay_us(100);
    
    if(ganancia==128) HX711_Pulso();
    else if(ganancia==32){    
            HX711_Pulso();
            __delay_us(100);
            HX711_Pulso();
         }
    else if(ganancia==64){
            HX711_Pulso();
            __delay_us(100);
            HX711_Pulso();
            __delay_us(100);
            HX711_Pulso();
         }

    return(dato);
    
}

signed long HX711_Promedio(unsigned char veces,unsigned char ganancia){
    
    signed long prom = 0;
    unsigned char cont;

    for(cont = 0; cont < veces; cont++){    
        prom = prom + HX711_Read(ganancia);
        __delay_ms(100);
    }
    return (prom / cont);
}

