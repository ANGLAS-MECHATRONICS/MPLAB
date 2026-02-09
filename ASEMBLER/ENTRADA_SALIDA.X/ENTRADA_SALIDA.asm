	    LIST P = PIC16F84A
	    include "p16f84a.inc"
	    __CONFIG _FOSC_XT & _WDTE_OFF & _PWRTE_ON & _CP_OFF
;====================================================================================

ORG 0
GOTO INICIO
ORG 5
	    
INICIO		BSF STATUS,RP0           ; BANKO 1
	        MOVLW B'11111'           ; CONFIGURO COMO ENTRADAS 
		MOVWF TRISA
		MOVLW B'00000000'        ;CONFIGURO COMO SALIDAS
		MOVWF TRISB
		BCF STATUS,RP0           ; BANKO 0
		MOVLW B'00000000'
		MOVWF PORTB
		
LEER_PUERTO	MOVF PORTA,W             ; MUEVA LO QUE LEE EN EL PORTA A W
		ANDLW B'00000111'        ; ENMASCARA 
		MOVWF PORTB
		GOTO LEER_PUERTO
 		
		END
		
	    


