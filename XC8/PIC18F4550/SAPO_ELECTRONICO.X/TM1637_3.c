#include <xc.h>
#include "config.h"
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "TM1637_3.h"
/*
 * COMANDO: Se utilizan para apuntar a registros de configuracion del modulo TM1637
 *      No estoy seguro si son en ese orden
 *      command1: Data command setting
 *      command2: Address command setting
 *      command3: Display control (nivel de brillo)
 * DATOS  : Es la informacion que va al comando apuntado
 * Frecuencia de operacion max 500kHz, tipico 420kHz
 * Maximo con este pic funciona a 100kHz = __delay_us(10)
 * Minimo con este pic funciona a 10kHz  = __delay_us(100)
 */

void Start_3(void){
 //para inciar la comunicacion se necesita CLK y DIO en HIGH
 //despues de esto se necesita mandar a low DIO   
   CLK_HIGH_3;     //declaro como entradas, y ya que tienen resistencias pull-up, empiezan en HIGH 
   DIO_HIGH_3;
   __delay_us(10);
   DIO_LOW_3;      
}

//Envia por el pin DIO los bits de un byte, envia serialmente los datos
void Write_Byte_3(uint8_t oneByte){
   for(uint8_t i=0; i<8; i++)
   {
      CLK_LOW_3;  //se necesita mandar a LOW el CLK para inciar la transmicion de datos
      
      if(oneByte & 0x01)
         DIO_HIGH_3;//DIO como entrada ya que tiene resistencia pull-up, DIO manda un 1
      else
         DIO_LOW_3; //DIO como salida, DIO manda un 0
      __delay_us(10);  //freq de operacion 10kHz 
      oneByte = oneByte >> 1;
      CLK_HIGH_3; //se necesita mandar a HIGH el CLK para culminar la transmicion de datos
      __delay_us(10);
   }
   
   DIO_HIGH_3; //DIO declaro como entrada
   CLK_LOW_3;   //bajo CLK, esto es despues de recibit el ulitmo dato o bit 8
}

//Función que permite saber si el dato o comando enviado al display TM1637 ha sido recibido y procesado correctamente
void Ack_3(void){
   //despues del enviar el bit 8 y bajar CLK a LOW, DIO baja a LOW automaticamente
   __delay_us(10); //espero 6 ya q tiene un pulso bajo y alto de 3us cada uno
   while(DIO_IN_3);//mientras este recibiendo el Ack_3 permanecer en el bucle
   CLK_HIGH_3; //una vez recibido el Ack_3, subimos CLK
   __delay_us(10); //viendo con el analizador logico, se genera este tiempo 
   DIO_LOW_3; //declaro DIO cono salida para mandar datos
   CLK_LOW_3; //mando CLK a LOW
}

//Secuencia de paro, necesaria para el correcto funcionamiento del protocolo de comunicación con el display TM1637
void Stop_3(void){
   CLK_LOW_3;
   __delay_us(10);
   DIO_LOW_3;
   __delay_us(10);
   CLK_HIGH_3;
   __delay_us(10);
   DIO_HIGH_3;
}

//Inicializa y ajusta el brillo del display TM1637
void TM1637_Init_3(uint8_t BRIGHT){
   Start_3();
   Write_Byte_3(0x88 | BRIGHT); //Configuración de comandos de visualización B7:1 B6:0  
   Ack_3();
   Stop_3();
}

uint8_t segDig_3(uint8_t segment){
    switch(segment){      
        case  0: segment=0x3F;break;//0
        case  1: segment=0x06;break;//1
        case  2: segment=0x5B;break;//2
        case  3: segment=0x4F;break;//3
        case  4: segment=0x66;break;//4
        case  5: segment=0x6D;break;//5
        case  6: segment=0x7D;break;//6
        case  7: segment=0x07;break;//7
        case  8: segment=0x7F;break;//8
        case  9: segment=0x6F;break;//9 
        case 10: segment=0x00;break;//10 no muestra nada en los segmentos
    } 
    return segment; 
}
//Esta función envía al módulo TM1637 un byte con la representación en 7 segmentos en la posción nDigit
void TM1637_Dig_Num_3(uint8_t digito, uint8_t segment){   
   //command1
   Start_3();
   Write_Byte_3(0x44); //apunto a "Data command setting" de "Fix address"
   Ack_3();
   Stop_3(); 
   //command2
   Start_3();
   Write_Byte_3(0xC0 | (digito & 0x07)); //mando el dato del digito (B7:1 B6:1)  1100 0xxx
   Ack_3(); 
   //Data1
   Write_Byte_3(segDig_3(segment)); //mando el dato de los segmendos LSB MSB, hgfedcba
   Ack_3();
   Stop_3();
}

//Envía 4 caracteres al módulo TM1637 desde la posición 0 hasta la 4 de los segmentos
void TM1637_Numeros_3(uint8_t segD0, uint8_t segD1, uint8_t segD2, uint8_t segD3, uint8_t segD4){
   //command1 "Address Auto"
   Start_3();
   Write_Byte_3(0x40);
   Ack_3();
   Stop_3();
   Start_3();
   //command2  "Digito 0" aumenta automaticamente el digito
   Write_Byte_3(0xC0);
   Ack_3();
   //Data1-DataN
   Write_Byte_3(segDig_3(segD0));
   Ack_3();
   Write_Byte_3(segDig_3(segD1));
   Ack_3();
   Write_Byte_3(segDig_3(segD2));
   Ack_3();
   Write_Byte_3(segDig_3(segD3));
   Ack_3();
   Write_Byte_3(segDig_3(segD4));
   Ack_3();   
   Stop_3();
}
void TM1637_Clear_3(void){ 
    TM1637_Numeros_3(10,10,10,10,10);    
}

void TM1637_3(uint16_t numero){//muestra el numero en el display
    uint8_t dig1,dig2,dig3,dig4,dig5;
    dig1 = numero/10000; 
    dig2 = (numero/1000)%10;
    dig3 = (numero/100)%10;
    dig4 = (numero/10)%10;
    dig5 = numero%10;
    TM1637_Numeros_3(dig1,dig2,dig3,dig4,dig5);
}
