/*
 * File:   main.c
 * Author: Giovanny Anglas Cajahuaman
 * Creado: 15 de Marzo de 2022, 09:35 AM
 */

#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include "config.h"

#include "GLCD128x64_ST7920_SPI.h"
#include "IMAGENES.h"
          
void main(void) {
    ADCON1 = 0x0F;      //todos los pines del PORTA como digitales
    OSCCON = 0x72;      //oscilador interno a 8Mhz
     
    GLCD_Init_SPI();

    while(1){      
        
        GLCD_FillScreenGraphics_SPI(microchip);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert_SPI(microchip); 
        __delay_ms(1000);        
        GLCD_FillScreenGraphics_SPI(tool);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert_SPI(tool); 
        __delay_ms(1000);
        GLCD_FillScreenGraphics_SPI(car);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert_SPI(car); 
        __delay_ms(1000);
        GLCD_FillScreenGraphics_SPI(fry);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert_SPI(fry); 
        __delay_ms(1000);
         GLCD_FillScreenGraphics_SPI(mplab);  
        __delay_ms(1000);                         
        GLCD_FillScreenGraphics_Invert_SPI(mplab); 
        __delay_ms(1000);
        GLCD_ClearGraphics_SPI();
          
        GLCD_WriteText_SPI(0,0,"Giovanny Anglas ");
        GLCD_WriteText_SPI(1,0,"   PIC18F2550   ");
        GLCD_WriteText_SPI(2,0,"  GLCD 128x64   ");
        GLCD_WriteText_SPI(3,0,"  DRIVER ST7920 ");
        __delay_ms(1000);
        
        GLCD_ClearText_SPI();
    }
    
}