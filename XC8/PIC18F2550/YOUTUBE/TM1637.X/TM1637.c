#include <xc.h>
#include "config.h"
#include <stdint.h> //para uint8_t,uint16_t,etc
#include "TM1637.h"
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

void Start(void){
 //para inciar la comunicacion se necesita CLK y DIO en HIGH
 //despues de esto se necesita mandar a low DIO   
   CLK_HIGH;     //declaro como entradas, y ya que tienen resistencias pull-up, empiezan en HIGH 
   DIO_HIGH;
   __delay_us(10);
   DIO_LOW;      
}

//Envia por el pin DIO los bits de un byte, envia serialmente los datos
void Write_Byte(uint8_t oneByte){
   for(uint8_t i=0; i<8; i++)
   {
      CLK_LOW;  //se necesita mandar a LOW el CLK para inciar la transmicion de datos
      
      if(oneByte & 0x01)
         DIO_HIGH;//DIO como entrada ya que tiene resistencia pull-up, DIO manda un 1
      else
         DIO_LOW; //DIO como salida, DIO manda un 0
      __delay_us(10);  //freq de operacion 10kHz 
      oneByte = oneByte >> 1;
      CLK_HIGH; //se necesita mandar a HIGH el CLK para culminar la transmicion de datos
      __delay_us(10);
   }
   
   DIO_HIGH; //DIO declaro como entrada
   CLK_LOW;  //bajo CLK, esto es despues de recibir el ulitmo dato o bit 8
}

//Función que permite saber si el dato o comando enviado al display TM1637 ha sido recibido y procesado correctamente
void Ack(void){
   //despues del enviar el bit 8 y bajar CLK a LOW, DIO baja a LOW automaticamente
   __delay_us(10); //espero 6 ya q tiene un pulso bajo y alto de 3us cada uno
   while(DIO_IN);//mientras este recibiendo el ACK permanecer en el bucle
   CLK_HIGH; //una vez recibido el ACK, subimos CLK
   __delay_us(10); //viendo con el analizador logico, se genera este tiempo 
   DIO_LOW; //declaro DIO como salida para mandar datos
   CLK_LOW; //mando CLK a LOW
}

//Secuencia de paro, necesaria para el correcto funcionamiento del protocolo de comunicación con el display TM1637
void Stop(void){
   CLK_LOW;
   __delay_us(10);
   DIO_LOW;
   __delay_us(10);
   CLK_HIGH;
   __delay_us(10);
   DIO_HIGH;
}

//Inicializa y ajusta el brillo del display TM1637
void TM1637_Init(uint8_t BRIGHT){
   Start();
   Write_Byte(0x88 | BRIGHT); //Configuración de comandos de visualización B7:1 B6:0  
   Ack();
   Stop();
}

uint8_t segDig(uint8_t segment){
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
void TM1637_Dig_Num(uint8_t digito, uint8_t segment){   
   //command1
   Start();
   Write_Byte(0x44); //apunto a "Data command setting" de "Fix address"(direccion fija)
   Ack();
   Stop(); 
   //command2
   Start();
   Write_Byte(0xC0 | (digito & 0x07)); //mando el dato del digito (B7:1 B6:1)  1100 0xxx
   Ack(); 
   //Data1
   Write_Byte(segDig(segment)); //mando el dato de los segmendos LSB MSB, hgfedcba
   Ack();   
   Stop();
}

//Envía 4 caracteres al módulo TM1637 desde la posición 0 hasta la 4 de los segmentos
void TM1637_Numeros(uint8_t segD0, uint8_t segD1, uint8_t segD2, uint8_t segD3){
   //command1 "Address Auto"
   Start();
   Write_Byte(0x40);
   Ack();
   Stop();
   Start();
   //command2  "Digito 0" aumenta automaticamente el digito
   Write_Byte(0xC0);
   Ack();
   //Data1-DataN
   Write_Byte(segDig(segD0));
   Ack();
   Write_Byte(segDig(segD1));
   Ack();
   Write_Byte(segDig(segD2));
   Ack();
   Write_Byte(segDig(segD3));
   Ack();
   Stop();
}
void TM1637_Clear(void){ 
    TM1637_Numeros(10,10,10,10);    
}

void TM1637(uint16_t numero){//muestra el numero en el display
    //Para 4 cifras
    uint8_t dig1,dig2,dig3,dig4;
    dig1 = numero/1000;
    dig2 = (numero/100)%10;
    dig3 = (numero/10)%10;
    dig4 = numero%10;
    TM1637_Numeros(dig1,dig2,dig3,dig4);
    
    //Para 3 cifras
    //uint8_t dig1,dig2,dig3;
    //dig1 = numero/100;
    //dig2 = (numero/10)%10;
    //dig3 = numero%10;
    //TM1637_Numeros(dig1,dig2,dig3,10);
            
    //Para 2 cifras
    //uint8_t dig1,dig2;
    //dig1 = numero/10;
    //dig2 = numero%10;
    //TM1637_Numeros(dig1,dig2,10,10);    
}

