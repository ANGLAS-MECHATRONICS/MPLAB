	LIST P = PIC16F84A
	#include "p16f84a.inc"

	; CONFIG
	; __config 0x3FF1
	 __CONFIG _FOSC_XT & _WDTE_OFF & _PWRTE_ON & _CP_OFF    
;=============================================================================================
 CONTADOR1 EQU 0X0C                      ; CREO VARIABLES Y ALMACENO EN EL ESPACIO DE MEMORIA DE 0X0C
 CONTADOR2 EQU 0X0D
 CONTADOR3 EQU 0X0E
 
 ORG 0
 GOTO INICIO
 ORG 5
;RETARDO 770uS*0XFF*5=0.982seg=982ms
RETARDO    MOVLW 0XFF           ; 1
           MOVWF CONTADOR1      ; 1
	   MOVLW 0XFF           ; 1
	   MOVWF CONTADOR2      ; 1
	   MOVLW 0X05           ; 1
	   MOVWF CONTADOR3      ; 1 = 6uS
	   
WAIT	   DECFSZ CONTADOR1,F   ; DECREMENTO HASTA QUE SEA 0, SI ES CERO SALTA
	   GOTO WAIT            ; 6+(255*1+1)+(254*2)=770uS
	   
	   MOVLW 0XFF           ; 1
	   MOVWF CONTADOR1      ; 1
	   
	   DECFSZ CONTADOR2,F   ; DECREMENTO
	   GOTO WAIT            ; 
	   
	   MOVLW 0XFF           ; 1
	   MOVWF CONTADOR1      ; 1
	   MOVLW 0XFF           ; 1
	   MOVWF CONTADOR2      ; 1
	   
	   DECFSZ CONTADOR3,F   ; DECREMENTO
	   GOTO WAIT            ; 
	   RETURN
	   
	   
	   
	    
	    
 
INICIO	    BSF STATUS,RP0       ; DIRECCIONAMOS AL BANKO 1
	    CLRF TRISA           ; COLOCAMOS EN SALIDA TODO EL PUERTO A
	    MOVLW 0X07           ; CONFIGURAMOS EN 00000111 EL SIGUIENTE REGISTRO
	    MOVWF OPTION_REG     ;
	    BCF STATUS,RP0       ; DIRECCIONAMOS AL BANKO 0
		    
PROGRAMA    BSF PORTA,0
	    CALL RETARDO
	    BCF PORTA,0
	    CALL RETARDO
	    GOTO PROGRAMA
		    
	    END


