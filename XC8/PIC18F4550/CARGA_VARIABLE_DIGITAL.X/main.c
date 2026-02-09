/*
 * File:   main.c
 * Author: Giovanny Anglas Cajahuaman
 *
 * Creado    : 05 de junio de 2021, 10:03 AM
 * Culminado : 28 de julio de 2021, 11:30 PM
 */

//incluimos los registros del pic18f4550 que estamos usando
#include <xc.h>       
#include <stdio.h>
#include "config.h"
//Incluyo todas las librerias que realice para para cada modulo y/o sensor a utilizar
#include "GLCD128x64_ST7920.h"
#include "DAC_14BITS.h"
#include "ENCODER_ROT.h"
#include "IMAGENES.h"
#include "TMR0_CONT.h"
#include "ADC.h"
#include "FUNCION_MAP.h"
#include "I2C.h"
#include "ADS1115.h"

#define ventilador LATCbits.LC2  //pin del ventilador

float shunt=0.413; //valor de la resistencia shunt 
int Dac=0;         //dac de 14bits valores de (0 - 2^14)

float calCurrent;  //calibrar amperios
float calVoltios;  //calibrar voltaje
float calDac;      //calibrar el voltaje del Dac R2R

float Voltios;     //lectura del ADS11115 CANAL A0
float Shunt_mV;    //lectura del ADS11115 CANAL A1
float Shunt_mA;    //convetir la lectura de Shunt_mv a mA
float Dac_mV;      //lectura del ADS11115 CANAL A3 (no use el A2 ya que lo queme jaja)
float Dac_mA;      //convetir la lectura de Dac_mv a mA
float Potencia;    
//buffers para almancenar los datos convertidos a string para mandar al LCD 
//Hasta 16 caracteres, ya que usare maximo numero de 4 cifras al convertir a string 
//deberia poner 4 pero, no hay problema con esto (hagan pruebas)
char buffer_Dac[16];     
char buffer_Voltios[16];
char buffer_Shunt_mV[16];
char buffer_Shunt_mA[16];
char buffer_Dac_mV[16];
char buffer_Dac_mA[16];
char buffer_Potencia[16];

int contButton=0;
int powerSupply=2;
int paso_Encoder=1;

/*
 * //////////////////////////// MEDIR VOLTAJE ////////////////////////
 * EL VOLTAJE SE MIDE ASI EN CUALQUIER CANAL DEL ADS1115: 
 *         V = ADS1115_Read(0)*0.0001875 -> (0V - 6.144V)
 * 
 * Ley de Ohm:
 * V = I * Rshunt
 * I = V/Rshunt
 * I = ADS1115_Read(0)*0.0001875/Rshunt        
 *
 * Ya que el voltaje tiene un divisor de resistencias de 1k y 20k para leer hasta 100Voltios
 * Formula de divisor resistivo: Volt*(1k)/(20k+1k)
 *
 * Reemplazando en la ley de ohm
 *
 * V*(1k)/(20k+1k) = (ADS1115_Read(0)*0.0001875/Rshunt)*Rshunt
 * V*0.047619 = ADS1115_Read(0)*0.0001875
 * V = ADS1115_Read(0)*0.0039375
 *
 * Entonces la constante es 0.003975 la cual no va ser tan exacta
 * Es por eso que agregamos un potenciometro de calibracion calCurrent
 * Para sumarle un valor entre 0.0000001 - 0.0000800 ala constante y asi obtener una medicion mas precisa
 * Podriamos restarle tmbn y eso ya depende de cada uno yo coloque ese rango podrias aumentar o disminuirlo
 * 
 ///////////////////////////////////////////////////////////////////////////////////////
 * PARA MEDIR CORRIENTE
 * 
 * Ya que el la shunt que estoy usando es de 0.4ohmios y voya extraer un maximo de 5Amperios
 * entonces el voltaje que caera en la shunt sera la siguiente: 
 * V = I * Rshunt
 * V = 5 * 0.4
 * V = 2
 * Recuerde usar una shunt de valor maximo de 1ohmio ya que de esta manera tendremos una caida 
 * maximo de 5 voltios para mandar al ADS1115 y no quemar las entradas de este modulo.
 * Reemplazando en la ley de ohm
 *
 * V  = I * Rshunt
 * (ADS1115_Read(1)*0.0001875) = I * Rshunt
 * I = (ADS1115_Read(1)*0.0001875)/Rshunt         -> En A
 * I = ((ADS1115_Read(1)*0.0001875)/Rshunt)*1000  -> En mA
 */

const float constCurrent = 0.00018750;  // +/- 6.144V  1 bit = 0.1875mV   (6.144/32768)
const float constVolt = 0.0039375;            
unsigned long millis_count=0;
unsigned long t1=0;
char bit_anterior = 0, bit_actual = 0, bit_armado = 0; //variables para el enconder rotativo
//variables para el pulsador del encoder
char mem=0;
unsigned int suma=1;

void __interrupt() interrupcion(){//cada 5ms
    if(TMR0IF==1){    //(INTCONbits.TMR0IF==1) es lo mismo   
        TMR0IF=0;     //clareo la bandera del TMR0, (INTCONbits.INT0IF=0) es lo mismo
        TMR0H = 0xD8; //recargo el mismo valor
        TMR0L = 0xF0;
        millis_count++;
        //aqui entra el codigo 
        //FUNCION PARA LEER EL ENCODER ROTATIVO 
        // Me base de aqui: https://www.youtube.com/watch?v=6c5nL2tcCs0&t=607s
        bit_actual = (DT << 1) | CLK;
        bit_armado = (bit_anterior << 2) | bit_actual; 
        bit_anterior = bit_actual;        
        if( (bit_armado==14)||(bit_armado==7) )Dac+=paso_Encoder; 
        if( (bit_armado==4) ||(bit_armado==2) )Dac-=paso_Encoder;
        if(Dac<=0)Dac=0;
        if(Dac>=0x3FFF)Dac=0x3FFF; // 2^14 = 16384 (16383 VALORES = 0x3FFF)   
    }
}
////////// FUNCION PARA DEVOLVER EL TIEMPO TRANSCURRIDO CADA 5ms /////
//Aprovechamos que estoy generando un tiempo de 5ms con el timer0 para leer el encoder rotativo
//cada 5ms aumenta en 1 la variable "millis_count" 
//es decir si pasa 1000ms entonces millis_count=200;
unsigned long millis(){
    return(millis_count); //retorna el valor del contador
}

void main(void) {
    TRISCbits.RC2=0;        //pin del ventilador COMO SALIDA
    ventilador = 1;         //inicio ventilador encendido
    OSCCON = 0x72;          //oscilador interno a 8Mhz  
    //Inicializo todos los modulos que usare para este proyecto
    GLCD_Init();
    DAC_Init();
    Encoder_Init();
    TMR0_Init();
    ADC_Init(TAD_8,FOSC_4);
    I2C_Master_Init(100000);   
    //Muestro un logo al inicio en la LCD grafica o GLCD
    GLCD_EnableGraphics();                     //habilito los graficos
    GLCD_FillScreenGraphics(logo_prisma_cem);  //muestro la imagen en la lcd
    __delay_ms(2000);                          //espero 3 segundos 
    GLCD_DisableGraphics();                    //desabilito los graficos
    GLCD_WriteText(2,6,"OFF");   
    
    while(1){
     
        //Vario el voltaje del gate gradualmente de 0v - 5V con una resolucion de 5/(2^14) = 305.18uV
        //DAC_Send(Dac);  //envio de 0 a 2^14 bits (0-16383)
        //sprintf(buffer_Dac,"DAC = %d",Dac);
        //GLCD_WriteText(0,0,buffer_Dac); //Descomentar para tener las mediciones necesarias en la lcd y hacer pruebas o calibrar
         
        calVoltios = map(ADC_Read(0),0.0,1023.0,0.0000001,0.0000800);  //calibrar el voltaje  
        calCurrent = map(ADC_Read(1),0.0,1023.0,0.0000001,0.0000800);  //calibrar la corriente
        calDac     = map(ADC_Read(2),0.0,1023.0,0.0000001,0.0000800);  //calibrar voltaje del Dac
        
        //Medicion del voltaje de la fuente a probar
        //sin sumar caida de voltaje 
        //ADS_Voltios = ADS1115_Read(0)*(constVolt + calVoltios);  
        
        //con sumar caida de voltaje 
        //Ya que cuando extraemos una corriente alta la tension cae en algunas fuentes a probar      
        //Esa ecuacion es un calculo deducido de mi parte haciendo varias pruebas: (Shunt_mV*0.000035)
        Voltios = ADS1115_Read(0)*(constVolt + calVoltios)+ (Shunt_mV*0.000035); 
        //sprintf(buffer_Voltios,"V=%2.1fV",Voltios);
        //Hago esta condicional para que al momento de no tener nada conectado no me muestre valores erroneos o aleatorios (probar primero descomentando la linea anterior y comentar esta)
        if(Voltios >= 0.0 && Voltios <= 100.0) sprintf(buffer_Voltios,"V=%2.1fV",Voltios);
         
        //Mide el voltaje que cae en la shunt (multiplicado por 1000 para mV)
        Shunt_mV = (ADS1115_Read(1)*(constCurrent + calCurrent)*1000);  
        sprintf(buffer_Shunt_mV,"S%4.0fmV",Shunt_mV); 

        //Uso ley de ohm para calcular la corriente que pasa por la shunt I = Vshunt/Rshunt
        Shunt_mA = (Shunt_mV/shunt);
        //sprintf(buffer_Shunt_mA,"AMP=%4.0fmA",Shunt_mA);
        //Hago esta condicional para que al momento de no tener nada conectado no me muestre valores erroneos o aleatorios (probar primero descomentando la linea anterior y comentar esta)
        if(Shunt_mA >= 0.0 && Shunt_mA <= 5000.0) sprintf(buffer_Shunt_mA,"AMP=%4.0fmA",Shunt_mA);
        
        //Mide el votaje de la salida del Dac de 14bits (multiplicado por 1000 para mV)
        Dac_mV = (ADS1115_Read(3)*(constCurrent + calDac)*1000);
        sprintf(buffer_Dac_mV,"D%4.0fmV",Dac_mV);
        
        //Ya que el voltaje que cae en la shunt es igual al voltaje del Dac (Shunt_mV = Dac_mV)
        //Podemos controlar la corriente que queramos extraer de la fuente 
        //Ejemplo: si shunt=0.4ohmios y el voltaje que cae en la shunt es por ejemplo 400mV 
        //Entonces esta circulando por ley de ohm(I=Vshunt/Rshunt) una corriente de 1000mA 
        //Entonces si seteamos el voltaje del Dac en 400mV tendremos una corriente de 1000mA 
        //Por lo que tenemos que convertir estos valores del Dac (0-16383) a voltios 
        //El Dac nos da valores de 0-16383 y voltajes de 0-5V(Vcc o voltaje de alimentacion del pic) en la practica este valor puede variar en mi caso es 5.13V )      
        //Para eso es solo una regla de 3 simple:(Dac*5.13/16383)-->Dac * 0.000313(V)-->Dac * 0.313(mV) 
        //Convertimos los valores del dac a voltios y hacemos ley de ohm para calcular la corriente a setear
        //Le sumo 85 ya que es los mA minimos que podremos extraer 
        //Porque al inicio en mi caso tengo un Vshunt de 34mV y eso no lo puedo evitar (34/0.4 = 85mA)
        Dac_mA = (Dac * 0.313/shunt)+85;   
        sprintf(buffer_Dac_mA,"SET=%4.0fmA",Dac_mA);
        
        //Mido la potencia en Watts con ley de watt P = V * I
        Potencia = Voltios * Shunt_mA/1000;
        //sprintf(buffer_Potencia,"W=%2.1fW",Potencia);
        //Hago esta condicional para que al momento de no tener nada conectado no me muestre valores erroneos o aleatorios (probar primero descomentando la linea anterior y comentar esta)
        if( (Voltios >= 0.0 && Voltios <= 100.0) && (Shunt_mA >= 0.0 && Shunt_mA <= 5000.0) ) sprintf(buffer_Potencia,"W=%2.1fW",Potencia);
        
        //Realizo la funcion "millis()" que hace lo mismo que en el IDE de arduino
        //Muestro en la GLCD cada 200*5=1000ms para que los valores no esten oscilando mucho
        if(millis()-t1>=200){   
            //Descomentar para tener todas las mediciones necesarias en la lcd y hacer pruebas o calibrar
            /*GLCD_WriteText(1,0,buffer_Voltios);                   
            GLCD_WriteText(2,0,buffer_Shunt_mV);
            GLCD_WriteText(2,4,buffer_Shunt_mA);
            GLCD_WriteText(3,0,buffer_Dac_mV);
            GLCD_WriteText(3,4,buffer_Dac_mA);*/
            
            //Muestro los valores de la fuente a medir 
            GLCD_WriteText(0,0," CARGA VARIABLE ");
            GLCD_WriteText(1,0,buffer_Voltios);          //Muestro el voltaje      
            GLCD_WriteText(1,4,buffer_Potencia);         //Muestro la potencia
            //GLCD_WriteText(2,0,buffer_Dac_mA);         //esto es colocado en el programa principal
            GLCD_WriteText(3,0,buffer_Shunt_mA);         //Muestro los mA que se estan extrayendo                               
            if(Voltios  < 10.0) GLCD_WriteText(1,3," "); //Borro el caracter "V" de la lcd, aveces se queda en un espacio vacio y es molesto  
            if(Potencia < 10.0) GLCD_WriteText(1,7," "); //Borro el caracter "W" de la lcd, aveces se queda en un espacio vacio y es molesto
            t1=millis(); 
        } 
        
        //Codigo para el pulsador del encoder
        //Lo que hace es lo mismo que un toggle, solo con mi logica de programacio y sin delay
        //Es decir presiono una vez y activo la salida del dac, presiono otra vez y la desactivo
        if(SW == 0 && mem == 0){            
            mem = 1;}
        if(SW == 1 && mem == 1){
            suma++;
            mem = 0;              
        }
        if(suma==1){
            suma=2;
            paso_Encoder = 1;
            GLCD_WriteText(3,6,"1  ");
        }
        if(suma==3){
            suma=4;
            paso_Encoder = 13;
            GLCD_WriteText(3,6,"10 ");
        }
        if(suma==5){
            suma=0;
            paso_Encoder = 129;
            GLCD_WriteText(3,6,"100");
        }

        
        //Mantener presionado el SW2 por cierto tiempo
        if(SW == 0){
            contButton++;
            if(contButton>7){// 1.5seg aprox
                contButton=0;
                powerSupply++;
            }
        }       
        if(SW == 1 && contButton>0){contButton=0;}

        if(powerSupply==1){
            DAC_Send(Dac);
            GLCD_WriteText(2,6,"ON ");          
        }

        if(powerSupply==2){          
            powerSupply=0;
            DAC_Send(0);
            GLCD_WriteText(2,6,"OFF");            
        }
        
        
        
        
        
        
        
        //Al momento de mostrar "10.0" en la lcd, muestra caracteres erroneos ":.0"
        //El error se produce por usar en "%4.0f" el ".0f" es decir cero decimales 
        //Obviamente podria usar %d, pero en este caso cuando pasa de un numero de 1 cifra a 2 y luego regresas a 1 cifra no se borra en la lcd la cifra 2
        //Es por esta razon que uso el float con cero decimales "%4.0f" simulando a un numero entero y de esta manera no tengo el error anterior en la lcd
        //Y para solucionar eso agrego estas lineas de codigo
        if(Voltios  > 9.9   && Voltios   <= 10.0)   GLCD_WriteText(1,0,"V=10.0V ");
        if(Potencia > 9.9   && Potencia  <= 10.0)   GLCD_WriteText(1,4,"W=10.0W ");
        //Al momento de mostrar "1000" en la lcd, muestra caracteres erroneos ":00"
        //Y para solucionar eso agrego estas lineas de codigo        
        if(Shunt_mA > 999.0 && Shunt_mA  <= 1000.0) GLCD_WriteText(3,0,"AMP=1000mA");
        //Para este caso ya que el "GLCD_WriteText(2,0,buffer_Dac_mA)" esta en el programa principal
        //Lo solucione de esta manera, convirtiendo a entero el valor y sumandole 1 ya que en las pruebas me daba 999mA
        //Esto ya es cuestion de cada uno, y del ingenio que tengan para solucionarlo
        if(Dac_mA > 999.0 && Dac_mA <= 1000.0)sprintf(buffer_Dac_mA,"SET=%dmA",((int)Dac_mA)+1);
       
        GLCD_WriteText(2,0,buffer_Dac_mA);
    }//end while(1)
}//END void main()
