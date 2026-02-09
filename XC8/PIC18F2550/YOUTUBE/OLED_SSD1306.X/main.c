/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 23 de Octubre de 2022, 04:08 PM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>  //para la funcion "sprintf"
#include "config.h"
#include "OLED_SSD1306.h"
#include "IMAGENES.h"

char buff[16];

void main(void) {
    ADCON1 = 0x0F;    //todos los pines del PORTA como digitales
    OLED_Init();
  
    while(1){
        
        OLED_Print_Text(0,0,1," ANGLAS MECHATRONICS ");
        OLED_Print_Text(1,0,1,"LIBRERIA DISPLAY OLED");
        OLED_Print_Text(2,0,2," OLED SSD1306 ");       
        OLED_Print_Text(4,0,1,"0123456789-!#$%&/()=?");
        OLED_Print_Text(5,0,3,"ANGLAS");
        __delay_ms(4000);
        OLED_Clear();
		 
		OLED_Print_Text(0,12,1,"Velocidad = ");
		OLED_Print_Text(2,0,2,"Volumen = ");	
        OLED_Print_Text(5,16,3,"I=");
        
        float velocidad=35.7;
        float volumen=2.6;
        uint8_t corriente=19;
        
		for(uint8_t i=0; i<40;i++){ 
            sprintf(buff,"%2.1fm/s",velocidad);
            OLED_Print_Text(0,72,1,buff);
            velocidad=velocidad+0.1;

            sprintf(buff,"%2.1fml",volumen);
            OLED_Print_Text(2,83,2,buff);
            volumen=volumen+0.1;

            sprintf(buff,"%2dA",corriente);
            OLED_Print_Text(5,56,3,buff);
            corriente++;
            __delay_ms(100);
        }
		OLED_Clear();
	
		OLED_Print_Text(0,0,1, "PAGINA 01");
		OLED_Print_Text(1,1,1, "PAGINA 02");
		OLED_Print_Text(2,2,1, "PAGINA 03");
		OLED_Print_Text(3,3,1, "PAGINA 04");
		OLED_Print_Text(4,4,1, "PAGINA 05");
		OLED_Print_Text(5,5,1, "PAGINA 06");
		OLED_Print_Text(6,6,1, "PAGINA 07");
		OLED_Print_Text(7,7,1, "PAGINA 08");
		__delay_ms(500);	
		OLED_Print_Text(0,74,1, "PAGINA 01");
		OLED_Print_Text(1,73,1, "PAGINA 02");
		OLED_Print_Text(2,72,1, "PAGINA 03");
		OLED_Print_Text(3,71,1, "PAGINA 04");
		OLED_Print_Text(4,70,1, "PAGINA 05");
		OLED_Print_Text(5,69,1, "PAGINA 06");
		OLED_Print_Text(6,68,1, "PAGINA 07");
		OLED_Print_Text(7,67,1, "PAGINA 08");
		__delay_ms(4000);
		
		OLED_Imagen(house);__delay_ms(500);
		OLED_Imagen(mikro_logo);__delay_ms(500);
		OLED_Imagen(blink1);__delay_ms(500);
		OLED_Imagen(blink2);__delay_ms(500);	
		OLED_Clear();
      
    }     
}
