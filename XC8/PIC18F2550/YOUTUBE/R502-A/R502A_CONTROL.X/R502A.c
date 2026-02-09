#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include "config.h"
#include "R502A.h"
#include "UART.h"
#include "TIMERS_INTERRUPT.h"

/*
 * FORMATO DE DATOS A ENVIAR (DEL MICROCONTROLADOR AL FINGERPRINT)
 * 
 *                // 2bytes         4bytes       1byte   2bytes   1byte  4byte    2bytes
 *                // Header     Modulo Address     ID    Length    INST password CHECKSUM
 *                //_________ ___________________ ____ ___________ ____ ________ ________
 * uint8_t cmd[20]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF, ID ,0x00,length,0x13,password,checksum};
 * 
 * ID: paquete identificador 01: paquete de comando
 *                           02: paquete de datos
 *                           07: paquete de confirmacion
 *                           08: final paquete de datos
 * CHECKSUM = ID + Length + INST + DATOS
 * ******************************************************************************************
 * FORMATO DE DATOS A RECIBIR (DEL FINGERPRINT AL MICROCONTROLADOR)
 *   2bytes		   4bytes		1byte  2bytes  1byte							     16bytes									  	   2bytes
 *   Header	  Modulo Address      ID   Length   Conf						DATOS O LISTA DE PARAMETROS								  Checksum
 * 											           Status    SysID    Capacidad  Security   Modulo Address  PackLength   Baud
 * 										             _________	_________ _________ _________ __________________ _________ _________ _________			
 * _________ ___________________ ____ _________ ____ _______________________________________________________________________________ _________
 * 0xEF 0x01 0xFF 0xFF 0xFF 0xFF 0x07 0x00 0x13 0x00 0x00 0x00 0x00 0x00 0x00 0x96 0x00 0x03 0xFF 0xFF 0xFF 0xFF 0x00 0x02 0x00 0x06 0x04 0xB7
 
 */
  
void Fingerprint_Init(uint32_t baudrate){
    UART_Init(baudrate);
    __delay_ms(1000);//tiempo de inicializacion del fingerptinr 500-3000ms depende de la cantidad de huellas almacenadas que se tenga
    fingerLEDControl(FINGERPRINT_LED_OFF, 0, FINGERPRINT_LED_PURPLE,0);
}
void sendPackComand(uint8_t datos[],uint8_t t){
  for(uint8_t i=0; i<t; i++) UART_Write_Chr(datos[i]);
}

uint8_t VfyPwd(void){ 
    uint8_t VerifyPassword[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x13,0x00,0x00,0x00,0x00,0x00,0x1B};
    uint16_t checksum=0;
    uint8_t password[4];
    password[0] = (uint8_t)(fingerprint_password >> 24);
    password[1] = (uint8_t)(fingerprint_password >> 16);
    password[2] = (uint8_t)(fingerprint_password >> 8);
    password[3] = (uint8_t)(fingerprint_password);
    //edito solo el password de 4 bytes     
    VerifyPassword[10]=password[0]; 
    VerifyPassword[11]=password[1];
    VerifyPassword[12]=password[2];
    VerifyPassword[13]=password[3];
    checksum = (uint16_t)(27+VerifyPassword[10]+VerifyPassword[11]+VerifyPassword[12]+VerifyPassword[13]);//27 porq es la suma de VerifyPassword[6] al VerifyPassword[9] y le sumo la posiciones del password de 4 bytes
    VerifyPassword[14]=checksum>>8;
    VerifyPassword[15]=(uint8_t)checksum;
    sendPackComand(VerifyPassword,16);posDatosRX=0; 
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300); 
    
    return respFingerprint[9];
}

void ReadSysParameters(void){ 
    uint8_t ReadSystemPara[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x0F,0x00,0x13};
    sendPackComand(ReadSystemPara,12);posDatosRX=0;
    while(posDatosRX!=27);//el fingerprint responde con 28bytes(0-27), espera a recibir todos los bytes 
    __delay_us(300);
    FingerLibrarySize = respFingerprint[15];//guardo el valor de la cantidad de huellas que puede almacenar el sensor, para usarlo en F_Search
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

////////////////////////////////////////////////////////////////////////////////////
void F_GenImg(void){
    fingerLEDControl(FINGERPRINT_LED_FLASHING, 240, FINGERPRINT_LED_PURPLE,0);
    static uint8_t f_detect[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x01,0x00,0x05};
    //Detecta el dedo y almacena la imagen del dedo detectado en ImageBuffer mientras 
    //devuelve el código de confirmación    
    do{  
        sendPackComand(f_detect,12);posDatosRX=0;
        while(posDatosRX!=11); //espera a recibir los 12bytes de respuesta del Fingerprint para inmediatamente enviar otra vez f_detected
        __delay_us(300);//tiempo necesario de espera para el funcionamiento correcto, visto con un analizador logico        
    }while(respFingerprint[9]!=0); 
    //la respuesta demora 465ms visto con un analizador logico, pero el while realiza esa espera
    fingerLEDControl(FINGERPRINT_LED_ON, 0, FINGERPRINT_LED_PURPLE,0);
}

void F_Img2Tz_1(void){ 
    uint8_t f_imz2ch1[13]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x04,0x02,0x01,0x00,0x08};
    //Genera un archivo de caracteres a partir de la imagen original del dedo en ImageBuffer
    //y almaceno el archivo en CharBuffer1    
    sendPackComand(f_imz2ch1,13);posDatosRX=0;
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_Img2Tz_2(void){  
    uint8_t f_imz2ch2[13]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x04,0x02,0x02,0x00,0x09};
    //genera un archivo de caracteres a partir de la imagen original del dedo en ImageBuffer
    //y almaceno el archivo en CharBuffer2
    sendPackComand(f_imz2ch2,13);posDatosRX=0;
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_Search(void){
    uint8_t f_search[17]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x00,0x00,0x00,0x00};//busca del 0x00 0x00 al 0x00 0x96 (0x96=150 "numero maximo de huellas que puede almacenar")
    uint16_t checksum=0;  
    f_search[14]=FingerLibrarySize; //edito solo el PageID que es la cantidad de huellas que puede almacenar 0-127
    checksum = (uint16_t)(14+f_search[14]);//14 porq es la suma de f_search[6] al f_search[13] y le sumo la posicion que cantidad de huellas que puede almacenar
    f_search[15]=checksum>>8;
    f_search[16]=(uint8_t)checksum;      
    //para buscar en toda la biblioteca de dedos la plantilla que coincida con la de CharBuffer1 o 
    //CharBuffer2. Cuando se encuentre, se devolverá PageID
    sendPackComand(f_search,17);posDatosRX=0; 
    while(posDatosRX!=15);//el fingerprint responde con 16bytes(0-15), espera a recibir todos los bytes 
    __delay_us(300);  
}

void F_RegModel(void){
    uint8_t f_createModel[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x05,0x00,0x09};
    //Combina información de archivos de caracteres de CharBuffer1 y CharBuffer2 y generar 
    //una plantilla que se muestra tanto en CharBuffer1 como en CharBuffer2.
    sendPackComand(f_createModel,12);posDatosRX=0;
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_Store(uint8_t id){
    uint8_t f_storeModel[15]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x06,0x06,0x01,0x00,0x00,0x00,0x00};//modificamos el f_storeModel[12]
    uint16_t checksum=0;
    f_storeModel[12]=(uint8_t)id; //edito solo el PageID que es la cantidad de huellas que puede almacenar 0-127
    checksum = (uint16_t)(14+f_storeModel[12]);    //14 porq es la suma de f_storeModel[6] al f_storeModel[11] y le sumo la posicion donde voya almaecenar la huella en BufferID=1
    f_storeModel[13]=checksum>>8;
    f_storeModel[14]=(uint8_t)checksum;
    //Para almacenar la plantilla del búfer especificado (Buffer1/Buffer2) en la ubicación designada de Biblioteca Flash
    sendPackComand(f_storeModel,15);posDatosRX=0;    
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_DeletChar(uint8_t id){
    uint8_t f_delete[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,0x00,0x00,0x01,0x00,0x00}; //N= f_delete[12] y f_delete[13] = 0x00 y 0x01, ya q apartir de pageID solo eliminare 1 huella  
    uint16_t checksum=0;
    //f_storeModel[10] y f_storeModel[11] es el PageID a enviar, de estos solo edito el f_storeModel[11]
    //Ya que la capacidad maxima de huellas que puede almacenar es de 150 y este es un numero de 8 bits
    f_delete[11]=(uint8_t)id; //edito solo el PageID que es la cantidad de huellas que puede almacenar 0-127
    checksum = (uint16_t)(21+f_delete[11]);    //21 porq es la suma de f_delete[6] al f_storeModel[13] (dentro de esto esta el f_delete[11]=id) 
    f_delete[14]=checksum>>8;
    f_delete[15]=(uint8_t)checksum;
    //para eliminar un segmento (N) de plantillas de la biblioteca Flash iniciada desde el especificado ubicación (o ID de página);       
    sendPackComand(f_delete,16);posDatosRX=0;//envio el paquete de comandos y pongo a cero posicion de los datos de recepcion del UART    
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_TemplateNum(void){
    uint8_t f_template[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x1D,0x00,0x21}; 
    //lee el número de plantilla válido actual del fingerprint
    sendPackComand(f_template,12);posDatosRX=0;
    while(posDatosRX!=13);//el fingerprint responde con 14bytes(0-13), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

void F_Empty(void){
    uint8_t f_deleteAll[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x0D,0x00,0x11};
    //para eliminar todas las plantillas de la biblioteca Flash del fingerprint
    sendPackComand(f_deleteAll,12);posDatosRX=0;  
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}

uint16_t getFingerprintID(void){  
    uint16_t pageID;
    uint16_t score;
    
    F_GenImg();
    F_Img2Tz_1();      
    F_Search();
    
    switch(respFingerprint[9]){
        case 0: pageID = (uint16_t)(respFingerprint[10]<<8) | respFingerprint[11];//armo el numero ya que llega en 2 bytes separados
                score  = (uint16_t)(respFingerprint[12]<<8) | respFingerprint[13];//armo el numero ya que llega en 2 bytes separados              
           break;
        case 9: pageID = 0;//not finger found in database     
           break;
    }    
    return pageID;
}

void fingerLEDControl(uint8_t ctrl, uint8_t speed, uint8_t color, uint8_t count){
    uint8_t f_ledControl[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x35,0x00,0x00,0x00,0x00,0x00,0x00};
    uint16_t checksum=0;
    
    f_ledControl[10] = ctrl;
    f_ledControl[11] = 255-speed;
    f_ledControl[12] = color;
    f_ledControl[13] = count;   
    
    checksum = (uint16_t)(61+f_ledControl[10]+f_ledControl[11]+f_ledControl[12]+f_ledControl[13]);//61 porq es la suma de f_ledControl[6] al f_ledControl[9]  
    f_ledControl[14]=checksum>>8;
    f_ledControl[15]=(uint8_t)checksum;  
    //control del led del fingerprint
    sendPackComand(f_ledControl,16);posDatosRX=0;
    while(posDatosRX!=11);//el fingerprint responde con 12bytes(0-11), espera a recibir todos los bytes 
    __delay_us(300);
    
    while(respFingerprint[9]!=0);//si la comunicacion es correcta, devuelve un 0x00 y sale del bucle
}