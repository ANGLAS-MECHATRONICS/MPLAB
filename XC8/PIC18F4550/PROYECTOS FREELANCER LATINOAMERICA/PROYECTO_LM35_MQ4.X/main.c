/*
 * File:   main.c
 * Author: Giovanny Anglas
 *
 * Created on 3 de febrero de 2022, 09:10 AM
 */

#include <xc.h>
#include <stdint.h> //para uint8_t,uint16_t,etc
#include <stdio.h>
#include <pic18f4550.h>  //para la funcion "sprintf"
#include "config.h"

#include "ADC.h"
#include "UART.h"
#include "FUNCION_MAP.h"

#define buzzer LATBbits.LATB3

#define DS18B20_PIN_PORT PORTBbits.RB0
#define DS18B20_PIN_LAT  LATBbits.LB0
#define DS18B20_PIN_DIR  TRISBbits.TRISB0

int lm35;                     // creo dos variables para leer los datos de T° y H                                                                         //
char bufferT[16];
char bufferG[16];
int gas;

/////////////////////////////////////////////////////////////////////////////////////////////
char bufferTemp[16];
uint16_t raw_temp;
char     temp[] = "000.0000";
 
uint8_t ds18b20_start(void){
  
  DS18B20_PIN_DIR = 0;  // configure DS18B20_PIN pin as output
  DS18B20_PIN_LAT = 0;   // send reset pulse to the DS18B20 sensor
  __delay_us(500);      // wait 500 us
 
  DS18B20_PIN_DIR = 1;  // configure DS18B20_PIN pin as input
  __delay_us(100);      // wait 100 us to read the DS18B20 sensor response
 
  if (!DS18B20_PIN_PORT){
    __delay_us(400);    // wait 400 us
    return 1;           // DS18B20 sensor is present
  }
 
  return 0;   // connection error
}
 
void ds18b20_write_bit(uint8_t value){
  DS18B20_PIN_DIR = 0;  // configure DS18B20_PIN pin as output
  DS18B20_PIN_LAT = 0;
  
  __delay_us(2);        // wait 2 us
 
  DS18B20_PIN_LAT = value;
  __delay_us(80);       // wait 80 us
 
  DS18B20_PIN_DIR = 1;  // configure DS18B20_PIN pin as input
  __delay_us(2);        // wait 2 us
}
 
void ds18b20_write_byte(uint8_t value){
  for(uint8_t i = 0; i < 8; i++)
    ds18b20_write_bit(value >> i);
}
 
uint8_t ds18b20_read_bit(void){
  uint8_t value;
  
  DS18B20_PIN_DIR = 0;  // configure DS18B20_PIN pin as output
  DS18B20_PIN_LAT = 0;
  
  __delay_us(2);
 
  DS18B20_PIN_DIR = 1;  // configure DS18B20_PIN pin as input
  __delay_us(5);        // wait 5 us
 
  value = DS18B20_PIN_LAT;  // read and store DS18B20 state/////////////
  __delay_us(100);      // wait 100 us
 
  return value;
}
 
uint8_t ds18b20_read_byte(void){
  uint8_t value = 0;

  for(uint8_t i = 0; i < 8; i++)
    value |= ds18b20_read_bit() << i;
 
  return value;
}
 
uint8_t ds18b20_read(uint16_t *raw_temp_value){
  if (!ds18b20_start())   // send start pulse
    return 0;             // return 0 if error
 
  ds18b20_write_byte(0xCC);   // send skip ROM command
  ds18b20_write_byte(0x44);   // send start conversion command
 
  while(ds18b20_read_byte() == 0);  // wait for conversion complete
 
  if (!ds18b20_start())  // send start pulse
    return 0;            // return 0 if error
 
  ds18b20_write_byte(0xCC);  // send skip ROM command
  ds18b20_write_byte(0xBE);  // send read command
 
  // read temperature LSB byte and store it on raw_temp_value LSB byte
  *raw_temp_value  = ds18b20_read_byte();
  // read temperature MSB byte and store it on raw_temp_value MSB byte
  *raw_temp_value |= (uint16_t)(ds18b20_read_byte() << 8);
 
  return 1;   // OK --> return 1
}
/////////////////////////////////////////////////////////////////////////////////////////////

void main(void) {  
    OSCCON = 0x72; //oscilador interno a 8MHz
    TRISB=0;
    LATB=0;
    
    UART_Init(9600);
    ADC_Init(TAD_8,FOSC_4);
      
    while(1){  
        gas = map(ADC_Read(0),0,1023,0,100);  
        sprintf(bufferG,"%2.0f,",(float)gas);
        UART_Write_Text(bufferG);
        
        lm35 = (ADC_Read(1)*5000.0/1023)/10;          
        sprintf(bufferT,"%2.0f\n",(float)lm35);
        UART_Write_Text(bufferT);
        
        /////////////////////////////////////////////////////////////////////////
        if(ds18b20_read(&raw_temp)){
            if(raw_temp & 0x8000){  // if the temperature is negative         
              temp[0] = '-';             // put minus sign (-)
              raw_temp = (~raw_temp) + 1;  // change temperature value to positive form
            }else{
              if((raw_temp >> 4) >= 100)  // if the temperature >= 100 °C
                temp[0] = '1';            // put 1 of hundreds
              else                        // otherwise
                temp[0] = ' ';            // put space ' '
            }

            // put the first two digits ( for tens and ones)
            temp[1] = ( (raw_temp >> 4) / 10 ) % 10 + '0';  // put tens digit
            temp[2] =   (raw_temp >> 4)        % 10 + '0';  // put ones digit

            // put the 4 fraction digits (digits after the point)
            // why 625?  because we're working with 12-bit resolution (default resolution)
            temp[4] = ( (raw_temp & 0x0F) * 625) / 1000 + '0';          // put thousands digit
            temp[5] = (((raw_temp & 0x0F) * 625) / 100 ) % 10 + '0';    // put hundreds digit
            temp[6] = (((raw_temp & 0x0F) * 625) / 10 )  % 10 + '0';    // put tens digit
            temp[7] = ( (raw_temp & 0x0F) * 625) % 10 + '0';            // put ones digit
            
            sprintf(bufferTemp,"%2.0f,",temp);
            UART_Write_Text(bufferTemp);
          }
        /////////////////////////////////////////////////////////////////////////
        
        
        
        if(gas>=80 && lm35>=30){
            UART_Write_Chr('Z');
            buzzer=1;
            __delay_ms(2000);
            buzzer=0;            
        }else{
            buzzer=0;
        }           
    }   
}
