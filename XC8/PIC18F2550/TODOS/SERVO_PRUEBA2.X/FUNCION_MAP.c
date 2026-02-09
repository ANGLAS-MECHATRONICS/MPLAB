#include <xc.h>
#include "config.h"
#include "FUNCION_MAP.h"
// Me base de este blog : https://electgpl.blogspot.com/2015/08/despues-de-trabajar-con-ccs-y-arduino.html
double map(float valor, float entradaMin, float entradaMax, float salidaMin, float salidaMax){                                
    return ((((valor-entradaMin)*(salidaMax-salidaMin))/(entradaMax-entradaMin))+salidaMin); 
} 
