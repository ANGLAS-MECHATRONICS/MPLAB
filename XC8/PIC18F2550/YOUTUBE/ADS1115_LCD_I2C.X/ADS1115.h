#ifndef ADS1115_H
#define	ADS1115_H

int16_t ADS1115_Read(uint8_t canal);

#endif	/* ADS1115_H */

/*REGISTROS DE 16BITS
 * CONVERSION REGISTER: Contiene el resultado de las conversiones de 16bits 
 * CONFIG REGISTER:Controla modo de funcionamiento, datos , PGA, VELOCIDAD ETC
*/