#ifndef DFPLAYER_MINI_MP3_H
#define	DFPLAYER_MINI_MP3_H

// Respuestas del DFPlayer
uint8_t TFCard_En_Linea[10];
uint8_t U_Disk_En_Linea[10];

uint8_t TFCard_Insertada[10];
uint8_t Inserte_TFCard[10];

uint8_t U_Disk_Insertada[10];
uint8_t Inserte_U_Disk[10];

uint8_t Envio_Cmd_Ok[10];
uint8_t Envio_Cmd_Error[10];
/////////////////////////////////////////

uint8_t cmd_DFPlayer[10];

void Enviar_Cmd_DFPlayer(uint8_t *cmd); //enviar por UART comandos al DFPlayer para que este realiace las siguientes acciones
void DFPlayer_Next(void);           //siguiente cancion
void DFPlayer_Prev(void);           //cancion anterior
void DFPlayer_Mode(uint8_t mode);      //modo USB,TFCARD,AUX,etc
void DFPlayer_EQ(uint8_t eq);          //cambiar equalizador
void DFPlayer_Play(void);           //reproducir cancion
void DFPlayer_Pause(void);          //pausar cancion
void DFPlayer_Volume_Up(void);      //volumen +
void DFPlayer_Volume_Down(void);    //volumen -
void DFPlayer_Set_Volume(int8_t vol); //especificar volumen
void DFPlayer_Pista(uint8_t pista);    //pista(0-2999) 
void DFPlayer_Folder(uint8_t folder);  //especificar folder;
void DFPlayer_Folder_Pista(uint8_t folder, uint8_t pista); //reproducir "x" archivo de "x" carpeta

//compara la respuesta del modulo(al enviarle cualquier comando) con la respuestas que estan en 
//el datasheet para cada accion y de esta manera podemos saber por ejemplo si se se inserto un USB
//o si extrago la microSD, o si el comando que enviamos llego sin errores, etc
uint8_t DFPlayer_Respuesta(uint8_t r[10], uint8_t c[10]); //respuestas del modulo al enviarle un comando, 

#endif	/* DFPLAYER_MINI_MP3_H */

