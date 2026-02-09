#ifndef R502A_H
#define	R502A_H

#define FINGERPRINT_LED_BREATHING   0x01 //si necesita el 4to parametro "count"
#define FINGERPRINT_LED_FLASHING    0x02 //si necesita el 4to parametro "count" (si es "0" el led se mantiene parpadeando)
#define FINGERPRINT_LED_ON          0x03 //no necesita el 4to parametro "count", se puede colocar cualquier valor
#define FINGERPRINT_LED_OFF         0x04 //no necesita el 4to parametro "count", se puede colocar cualquier valor
#define FINGERPRINT_LED_GRADUAL_ON  0x05 //no necesita el 4to parametro "count", se puede colocar cualquier valor
#define FINGERPRINT_LED_GRADUAL_OFF 0x06 //no necesita el 4to parametro "count", se puede colocar cualquier valor

#define FINGERPRINT_LED_RED    0x01
#define FINGERPRINT_LED_BLUE   0x02
#define FINGERPRINT_LED_PURPLE 0x03

//Contraseña del sensor de huella digital
uint32_t fingerprint_password = 0; //0 - 4294967295 (0x00000000 - 0xFFFFFFFF) 4 bytes
uint8_t FingerLibrarySize;

void Fingerprint_Init(uint32_t baudrate);
void sendPackComand(uint8_t datos[],uint8_t t); //enviar todo el paquete de comandos del microcontrolador al fingerprint
void ChangePasswordTo(uint32_t new_password); //cambiar el password
void ChangeBaudrateTo(uint32_t baudrate);//cambiar el baudrate
uint8_t VfyPwd(void); //verificar el password
void showLCD_VfyPwd(void);//mostrarlos en la LCD las respuestas de VfyPwd
void ReadSysParameters(void);//leer los parametros del fingerprint
void showLCD_ReadSysPara(void);//mostrarlos en la LCD las respuestas de ReadSysParameters

void showLCD_F_Img2Tz(void);//mostrarlos en la LCD las respuestas de F_Img2Tz
void showLCD_F_RegModel(void);//mostrarlos en la LCD las respuestas de F_RegModel
uint16_t showLCD_F_Search(void);//mostrarlos en la LCD las respuestas de F_Search
void showLCD_F_Store(uint8_t contID);//mostrarlos en la LCD las respuestas de F_Store
void showLCD_F_DeletChar(uint8_t contID);//mostrarlos en la LCD las respuestas de F_DeletChar
void showLCD_F_TemplateNum(void);//mostrarlos en la LCD las respuestas de F_TemplateNum
void showLCD_F_Empty(void);//mostrarlos en la LCD las respuestas de F_Empty

//Lista de funciones para enrolar, buscar, eliminar huellas, etc
void F_GenImg(void);//detecta el dedo y lo almacena en Img_Buffer mientras devuelve el codigo de confirmacion 
void F_Img2Tz_1(void);//para generar un archivo de caracteres a partir de la imagen original del dedo en ImageBuffer y almaceno el archivo en CharBuffer1
void F_Img2Tz_2(void);//para generar un archivo de caracteres a partir de la imagen original del dedo en ImageBuffer y almaceno el archivo en CharBuffer2
void F_Search(void);//para buscar en toda la biblioteca de dedos la plantilla que coincida con la de CharBuffer1 o CharBuffer2. Cuando se encuentre, se devolverá PageID.
void F_RegModel(void);//Para combinar información de archivos de caracteres de CharBuffer1 y CharBuffer2 y generar una plantilla que se muestra tanto en CharBuffer1 como en CharBuffer2.
void F_Store(uint8_t id);//Para almacenar la plantilla del búfer especificado (Buffer1/Buffer2) en la ubicación designada de Biblioteca Flash.
void F_DeletChar(uint8_t id);//para eliminar un segmento (N) de plantillas de la biblioteca Flash iniciada desde el especificado ubicación (o ID de página);
void F_TemplateNum(void);//lee el número de plantilla válido actual del fingerprint
void F_Empty(void);//para eliminar todas las plantillas de la biblioteca Flash del fingerprint

uint16_t getFingerprintID(void);//funcion que devuelve el pageID o numero de ID de la huella grabada

void fingerLEDControl(uint8_t ctrl, uint8_t speed, uint8_t color, uint8_t count);//funcion para controlar el led del fingerprint R502-A

/*                              
uint8_t f_baudrate[14]    ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x05,0x0E,0x04,0x00,0x00,0x00}; 
uint8_t ReadSystemPara[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x0F,0x00,0x13}; 
uint8_t f_detect[12]      ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x01,0x00,0x05}; 
uint8_t f_imz2ch1[13]     ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x04,0x02,0x01,0x00,0x08};
uint8_t f_imz2ch2[13]     ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x04,0x02,0x02,0x00,0x09};
uint8_t f_createModel[12] ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x05,0x00,0x09};
uint8_t f_storeModel[15]  ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x06,0x06,0x01,0x00,0x00,0x00,0x00};//modificamos el f_storeModel[12]
uint8_t f_search[17]      ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x00,0x96,0x00,0xA4};//busca del 0x00 0x00 al 0x00 0x96 (0x96=150 "numero maximo de huellas que puede almacenar")
uint8_t f_delete[16]      ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,0x00,0x00,0x01,0x00,0x00}; //N= f_delete[12] y f_delete[13] = 0x00 y 0x01, ya q apartir de pageID solo eliminare 1 huella  
uint8_t f_template[12]    ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x1D,0x00,0x21}; 
uint8_t f_deleteAll[12]   ={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x0D,0x00,0x11}; 
uint8_t f_ledControl[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x35,0x00,0x00,0x00,0x00,0x00,0x00};
*/ 

#endif	/* R502A_H */