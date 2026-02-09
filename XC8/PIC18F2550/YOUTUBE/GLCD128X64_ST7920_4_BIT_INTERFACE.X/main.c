/*
 * File:   main.c
 * Author: Giovanny Anglas Cajahuaman
 *
 * Creado el 31 de marzo de 2021, 10:48 AM
 */
#include <xc.h>
#include <stdint.h>
#include <stdio.h>  
#include "config.h"

#include "GLCD128x64_ST7920.h"
#include "IMAGENES.h"

void main(void) {
    ADCON1 = 0x0F;      //todos los pines del PORTA,PORTB como digitales
    OSCCON = 0x72;      //oscilador interno a 8Mhz
     
    GLCD_Init();

    while(1){      
        
        GLCD_FillScreenGraphics(microchip);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert(microchip); 
        __delay_ms(1000);        
        GLCD_FillScreenGraphics(tool);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert(tool); 
        __delay_ms(1000);
        GLCD_FillScreenGraphics(car);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert(car); 
        __delay_ms(1000);
        GLCD_FillScreenGraphics(fry);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert(fry); 
        __delay_ms(1000);
         GLCD_FillScreenGraphics(mplab);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert(mplab); 
        __delay_ms(1000);
        GLCD_ClearGraphics();
          
        GLCD_WriteText(0,0,"Giovanny Anglas ");
        GLCD_WriteText(1,0,"   PIC18F2550   ");
        GLCD_WriteText(2,0,"  GLCD 128x64   ");
        GLCD_WriteText(3,0,"  DRIVER ST7920 ");
        __delay_ms(2000);
        
        GLCD_ClearText();
    }  
}