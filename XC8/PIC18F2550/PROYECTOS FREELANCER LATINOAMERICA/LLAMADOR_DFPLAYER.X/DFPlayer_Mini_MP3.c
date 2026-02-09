#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "DFPlayer_Mini_MP3.h"
#include "UART.h"
//Respuestas del modulo DFPlayer extraidas del datasheet
uint8_t U_Disk_En_Linea[10]={0x7E,0xFF,0x06,0x3F,0x00,0x00,0x01,0x00,0x00,0xEF}; //dato enviado del modulo al microcontrolador solo en la incializacion
uint8_t TFCard_En_Linea[10]={0x7E,0xFF,0x06,0x3F,0x00,0x00,0x02,0x00,0x00,0xEF}; //dato enviado del modulo al microcontrolador solo en la incializacion
//respuestas del modulo DFPlayer al insertar una unidad
uint8_t TFCard_Insertada[10]={0x7E,0xFF,0x06,0x3A,0x00,0x00,0x02,0x00,0x00,0xEF};
uint8_t Inserte_TFCard[10]  ={0x7E,0xFF,0x06,0x3B,0x00,0x00,0x02,0x00,0x00,0xEF};
//respuestas del modulo DFPlayer al extraer una unidad
uint8_t U_Disk_Insertada[10]={0x7E,0xFF,0x06,0x3A,0x00,0x00,0x01,0x00,0x00,0xEF};
uint8_t Inserte_U_Disk[10]  ={0x7E,0xFF,0x06,0x3B,0x00,0x00,0x01,0x00,0x00,0xEF};
//respuestas del modulo DFPlayer al enviar un comando
uint8_t Envio_Cmd_Ok[10]    ={0x7E,0xFF,0x06,0x41,0x00,0x00,0x00,0x00,0x00,0xEF};
uint8_t Envio_Cmd_Error[10] ={0x7E,0xFF,0x06,0x40,0x00,0x00,0x01,0x00,0x00,0xEF};

/////////////////////// START, VER, LEN, CMD, FB , P1H, P2L, CHECKSUM, END
///////////////////////   [0], [1], [2], [3], [4], [5], [6], [7], [8], [9]
uint8_t cmd_DFPlayer[10]={0x7E,0xFF,0x06,0x00,0x01,0x00,0x00,0x00,0x00,0xEF}; //FB en 1 para obtener las respuestas del modulo DFplayer al microcontrolador

//Funcion para enviar 10bytes al modulo DFPlayer
void Enviar_Cmd_DFPlayer(uint8_t *cmd){
    uint16_t checksum=0;
    uint8_t i;
    //El checksum es el complemento de la suma de los bytes del "1 al 6" (VER+LEN+CMD+FB+P1H+P2L)
    //El complemento de un numero es lo que le falta a dicho numero, para alcanzar el orden inmediato superior
    //Por ejemplo el complemento de 3000 es 7000 ---> (10000-3000)=7000
    for(i=1;i<7;i++){ //sumamos los bytes del 1 al 6 y lo almacenamos en "checksum"
        checksum += cmd[i];
    }
    //Ya que el checksum es un numero de 2bytes Ejemplo: 0xFEED(hex) ó 11111110 11101101(bin)
    //su inmediato superior deberia ser "1 00000000 00000000"(bin) = 0x10000(hex) = 0xFFFF+0x01 
    checksum = 0xFFFF + 0x01 - checksum ; //calculamos su complemento
    //Si por ejemplo el resultado del checksum no da: 0xFEBA
    cmd[7] = (uint8_t)(checksum >> 8); //extraigo el 1er byte 0xFE y lo almaceno en la posicion 7
    cmd[8] = (uint8_t) checksum;       //extraigo el 2do byte 0xBA y lo almaceno en la posicion 8
    
    for(i=0;i<10;i++){          //envio los 10bytes al modulo DFPlayer
        UART_Write_Chr(cmd[i]); 
    }
    //tiempo minimo para volver a mandar otro dato (esto lo saque al ver la señal con un analizador logico)
    //una trama de datos(10Bytes que estamos mandando) demora aprox 10.4905ms
    __delay_ms(11); 
}
//Cambio algunas posiciones del arreglo cmd_DFPlayer[10] y envio para controlar el modulo DFPlayer
void DFPlayer_Next(void){
    cmd_DFPlayer[3]=(uint8_t)0x01;//CMD = 0x01(datasheet) 
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}

void DFPlayer_Prev(void){
    cmd_DFPlayer[3]=(uint8_t)0x02;//CMD = 0x02(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}

void DFPlayer_Mode(uint8_t mode){
    cmd_DFPlayer[3]=(uint8_t)0x09;//CMD = 0x09(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)mode;//mando el modo 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}  

void DFPlayer_EQ(uint8_t eq){
    cmd_DFPlayer[3]=(uint8_t)0x07;//CMD = 0x07(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)eq;  //mando el tipo de Equializador
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}

void DFPlayer_Play(void){
    cmd_DFPlayer[3]=(uint8_t)0x0D;//CMD = 0x0D(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}
void DFPlayer_Pause(void){
    cmd_DFPlayer[3]=(uint8_t)0x0E;//CMD = 0x0E(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}
void DFPlayer_Volume_Up(void){
    cmd_DFPlayer[3]=(uint8_t)0x04;//CMD = 0x04(datasheet) 
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}
void DFPlayer_Volume_Down(void){
    cmd_DFPlayer[3]=(uint8_t)0x05;//CMD = 0x05(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    cmd_DFPlayer[6]=(uint8_t)0x00;//No tiene parametros, no mando nada 
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}
void DFPlayer_Set_Volume(int8_t vol){
    cmd_DFPlayer[3]=(uint8_t)0x06;//CMD = 0x06(datasheet)  
    cmd_DFPlayer[5]=(uint8_t)0x00;//parametro HIGH 0x00
    cmd_DFPlayer[6]=(uint8_t)vol; //parametro LOW  0x(vol)
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}

//Comparo respuestas del modulo DFPlayer con la respuesta segun el datasheet y devuelvo un "1" si son iguales o un "0" si no coinciden
uint8_t DFPlayer_Respuesta(uint8_t r[10], uint8_t c[10]){
    uint16_t checksum=0;
    uint8_t i;
    
    for(i=1;i<7;i++){
        checksum += r[i];
    }
    
    checksum = 0xFFFF + 0x01 - checksum ;
    
    r[7] = (uint8_t)(checksum >> 8); 
    r[8] = (uint8_t) checksum;  
    //comparo byte a byte
    if(r[0]==c[0] && r[1]==c[1] && r[2]==c[2] && r[3]==c[3] && r[4]==c[4] &&
       r[5]==c[5] && r[6]==c[6] && r[7]==c[7] && r[8]==c[8] && r[9]==c[9]){
        return 1;
    }else{
        return 0;
    }    
}

void DFPlayer_Pista(uint8_t pista){
    cmd_DFPlayer[3]=(uint8_t)0x03;  //CMD = 0x03(datasheet)
    cmd_DFPlayer[5]=(uint8_t)0x00;  //parametro HIGH 0x00
    cmd_DFPlayer[6]=(uint8_t)pista; //parametro LOW  pista
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}

void DFPlayer_Folder(uint8_t folder){
    cmd_DFPlayer[3]=(uint8_t)0x0F;  //CMD = 0x0F(datasheet) 
    cmd_DFPlayer[5]=(uint8_t)folder;//parametro HIGH folder
    cmd_DFPlayer[6]=(uint8_t)0x00; //parametro LOW 0x00
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
}  

void DFPlayer_Folder_Pista(uint8_t folder, uint8_t pista){
    cmd_DFPlayer[3]=(uint8_t)0x0F;  //CMD = 0x0F(datasheet) 
    cmd_DFPlayer[5]=(uint8_t)folder;//parametro HIGH folder
    cmd_DFPlayer[6]=(uint8_t)pista; //parametro LOW  pista
    Enviar_Cmd_DFPlayer(cmd_DFPlayer);
} 

