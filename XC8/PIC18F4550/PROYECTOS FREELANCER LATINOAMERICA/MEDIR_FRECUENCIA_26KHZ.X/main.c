#include <xc.h>
#include <stdint.h> 
#include <stdio.h> 
#include "config.h"
#include "LCD_I2C.h"

#include "TIMERS_INTERRUPT.h"

char buff[20];
float frequencia = 0;
uint32_t millis_count=0, t1=0;

void __interrupt() interrupcion() {
    
    /////TMR0
    if(TMR0IF==1){           //si se desborda el TMR0 y genera la interrupcion      
        INTCONbits.TMR0IF=0; //clareo la bandera del TMR0
        TMR0H = 0x48;        //recargo el mismo valor: 55536
        TMR0L = 0xE5;
        //aqui entra el codigo 
        millis_count++;    
    }
    
    /////////////// INTERRUPCION 
    if (INTCON3bits.INT2IF) { // Si la interrupción externa INT2 se activó
        static uint8_t  count = 0;
        static uint32_t start_time = 0;
        uint32_t end_time;

        // Captura el tiempo de la señal de frecuencia
        end_time = TMR1;

        if (count == 0) {
            start_time = end_time; // Primer pulso, guarda el tiempo de inicio
        } else {
            // Calcula la diferencia de tiempo entre los pulsos
            uint32_t period = end_time - start_time;
            start_time = end_time;

            // Calcula la frecuencia en Hz
            //uint32_t frequency = (_XTAL_FREQ / 4) / period;
            float frequency = 12000000 / period;
            frequencia = frequency/1000;
        }
        count++;
        if (count >= 2) {
            count = 0;
        }

        INTCON3bits.INT2IF = 0; // Limpia la bandera de interrupción
    }
}

uint32_t millis(void){
    return(millis_count); //retorna el valor del contador
}

void main(void) {
    ADCON1 = 0x0F;    // Todos los pines del PORTA como digitales
    TRISBbits.TRISB2 = 1; // RB2/INT2 como entrada

    
    TMR0_Init();
    TMR1_Init();
    
    LCD_I2C_Init();

    while(1) {
        /*if(millis() - t1 >= 1){
            sprintf(buff, "FREQ: %2.3fKhz", frequencia/1000);
            LCD_I2C_WriteText(0, 0, buff);
            t1 = millis();    
        }*/
        
        if(frequencia>20 && frequencia<28){
            sprintf(buff, "FREQ: %2.2fKhz", frequencia);LCD_I2C_WriteText(0, 0, buff);
        }
        
        //sprintf(buff, "FREQ: %2.3fKhz", frequencia);LCD_I2C_WriteText(0, 0, buff);__delay_ms(150);
        
    }            
}
