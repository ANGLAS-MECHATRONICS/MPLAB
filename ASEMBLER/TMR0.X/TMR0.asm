    LIST P = PIC16F84A
    #include "p16f84a.inc"

    ; CONFIG
    ; __config 0x3FF1
    __CONFIG _FOSC_XT & _WDTE_OFF & _PWRTE_ON & _CP_OFF
;=============================================================================================================
CONTADOR1 EQU 0X0C
CONTADOR2 EQU 0X0D
CONTADOR3 EQU 0X0E 
     
    
ORG 0
GOTO INICIO
ORG 5
 
;(1/4Mhz)*4*preescaler*128*contador ------>       
RETARDO     MOVLW .31
	    MOVWF CONTADOR1
BORRAR      CLRF TMR0
WAIT	    BTFSS TMR0,7       ;REVISA SI EL BIT 7 DEL TMR0 ESTA EN 1, SI LLEGO A 128? --- (1/4)*4*256*128 = 32ms
	    GOTO WAIT	    
	    DECFSZ CONTADOR1,F ; 32ms * 31 = 1.01seg 
	    GOTO BORRAR
	    RETLW 0            ;RETORNA DE UNA RUTINA, RETORNA CON UNA VALOR EN EL W 
	    
	    
	    
    
INICIO	    BSF STATUS,RP0      ; BANKO 1
	    MOVLW B'00000111'   ; 256
	    MOVWF OPTION_REG    ;PREESCALER A 256
	    MOVLW B'00000000'   ;CONFIGURO TODO COMO SALIDAS
	    MOVWF TRISA
	    BCF STATUS,RP0      ;BANKO 0
	    MOVLW B'00000000'
	    MOVWF PORTA
	 
ENCENDER    BSF PORTA,RA4
	    CALL RETARDO
	    BCF PORTA,RA4
	    CALL RETARDO
	    GOTO ENCENDER
	    
	    END
         	
    


