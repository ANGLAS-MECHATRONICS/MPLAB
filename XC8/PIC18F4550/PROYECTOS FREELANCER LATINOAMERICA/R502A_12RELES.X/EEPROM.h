#ifndef EEPROM_H
#define	EEPROM_H

void eeprom_writex(unsigned char dir, char data);
unsigned char eeprom_readx(unsigned char address);

#endif	/* EEPROM_H */

