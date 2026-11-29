/*
 * File:   Act3_Control_Solar_Velocidad_Motor.c
 * Author: Pablo Olivares Guerrero
 * Matricula: A07154400
 * Profesor Alejandro Aragon
 * Created on 23 de noviembre de 2026, 08:50 PM
 */
// CONFIG1L
#pragma config PLLDIV = 1       // PLL Prescaler Selection bits (No prescale (4 MHz oscillator input drives PLL directly))
#pragma config CPUDIV = OSC1_PLL2// System Clock Postscaler Selection bits ([Primary Oscillator Src: /1][96 MHz PLL Src: /2])
#pragma config USBDIV = 1       // USB Clock Selection bit (used in Full-Speed USB mode only; UCFG:FSEN = 1) (USB clock source comes directly from the primary oscillator block with no postscale)

// CONFIG1H
#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator (HS))
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Enable bit (Fail-Safe Clock Monitor disabled)
#pragma config IESO = OFF       // Internal/External Oscillator Switchover bit (Oscillator Switchover mode disabled)

// CONFIG2L
#pragma config PWRT = OFF       // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOR = OFF        // Brown-out Reset Enable bits (Brown-out Reset disabled in hardware and software)
#pragma config BORV = 3         // Brown-out Reset Voltage bits (Minimum setting 2.05V)
#pragma config VREGEN = OFF     // USB Voltage Regulator Enable bit (USB voltage regulator disabled)

// CONFIG2H
#pragma config WDT = OFF        // Watchdog Timer Enable bit (WDT disabled (control is placed on the SWDTEN bit))
#pragma config WDTPS = 32768    // Watchdog Timer Postscale Select bits (1:32768)

// CONFIG3H
#pragma config CCP2MX = ON      // CCP2 MUX bit (CCP2 input/output is multiplexed with RC1)
#pragma config PBADEN = OFF     // PORTB A/D Enable bit (PORTB<4:0> pins are configured as digital I/O on Reset)
#pragma config LPT1OSC = OFF    // Low-Power Timer 1 Oscillator Enable bit (Timer1 configured for higher power operation)
#pragma config MCLRE = ON       // MCLR Pin Enable bit (MCLR pin enabled; RE3 input pin disabled)

// CONFIG4L
#pragma config STVREN = OFF     // Stack Full/Underflow Reset Enable bit (Stack full/underflow will not cause Reset)
#pragma config LVP = OFF        // Single-Supply ICSP Enable bit (Single-Supply ICSP disabled)
#pragma config ICPRT = OFF      // Dedicated In-Circuit Debug/Programming Port (ICPORT) Enable bit (ICPORT disabled)
#pragma config XINST = OFF      // Extended Instruction Set Enable bit (Instruction set extension and Indexed Addressing mode disabled (Legacy mode))

// CONFIG5L
#pragma config CP0 = OFF        // Code Protection bit (Block 0 (000800-001FFFh) is not code-protected)
#pragma config CP1 = OFF        // Code Protection bit (Block 1 (002000-003FFFh) is not code-protected)
#pragma config CP2 = OFF        // Code Protection bit (Block 2 (004000-005FFFh) is not code-protected)
#pragma config CP3 = OFF        // Code Protection bit (Block 3 (006000-007FFFh) is not code-protected)

// CONFIG5H
#pragma config CPB = OFF        // Boot Block Code Protection bit (Boot block (000000-0007FFh) is not code-protected)
#pragma config CPD = OFF        // Data EEPROM Code Protection bit (Data EEPROM is not code-protected)

// CONFIG6L
#pragma config WRT0 = OFF       // Write Protection bit (Block 0 (000800-001FFFh) is not write-protected)
#pragma config WRT1 = OFF       // Write Protection bit (Block 1 (002000-003FFFh) is not write-protected)
#pragma config WRT2 = OFF       // Write Protection bit (Block 2 (004000-005FFFh) is not write-protected)
#pragma config WRT3 = OFF       // Write Protection bit (Block 3 (006000-007FFFh) is not write-protected)

// CONFIG6H
#pragma config WRTC = OFF       // Configuration Register Write Protection bit (Configuration registers (300000-3000FFh) are not write-protected)
#pragma config WRTB = OFF       // Boot Block Write Protection bit (Boot block (000000-0007FFh) is not write-protected)
#pragma config WRTD = OFF       // Data EEPROM Write Protection bit (Data EEPROM is not write-protected)

// CONFIG7L
#pragma config EBTR0 = OFF      // Table Read Protection bit (Block 0 (000800-001FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR1 = OFF      // Table Read Protection bit (Block 1 (002000-003FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR2 = OFF      // Table Read Protection bit (Block 2 (004000-005FFFh) is not protected from table reads executed in other blocks)
#pragma config EBTR3 = OFF      // Table Read Protection bit (Block 3 (006000-007FFFh) is not protected from table reads executed in other blocks)

// CONFIG7H
#pragma config EBTRB = OFF      // Boot Block Table Read Protection bit (Boot block (000000-0007FFh) is not protected from table reads executed in other blocks)

#include <xc.h>
#include <stdio.h>
#define _XTAL_FREQ     20000000     // 20-MHz crystal frequency
#include "Library_act4.h"
char data[16];

#define LED_TEMP    RC0
#define LED_LUZ     RC1
#define PWM_Frequency 8300 // PWM signal frequency
#define TMR2_Prescale 4 // Timer2 Prescaler selected for 4
#define TEMP_MIN           18.0           // Temperatura minima (C) donde el motor inicia apagado (0% PWM)
#define TEMP_MAX           30.0           // Temperatura maxima (C) donde el motor alcanza 100% de velocidad

unsigned int PDC10bit = 0;                // Variable de 10 bits para almacenar el ciclo de trabajo PWM
volatile unsigned char modo_sensor = 0;   // Bandera cambiada por interrupcion INT0: 0 = Temperatura, 1 = Luz
volatile unsigned char paro_boton = 0; // Bandera controlada por INT0: 0 = Operacion Normal, 1 = Paro/Pausa
float temp_actual = 0.0;                  // Almacena la ultima lectura de temperatura en grados Celsius
float velocidad_pwm = 0.0;                // Almacena el porcentaje actual de velocidad del motor (0-100%)
float luz_actual = 0.0;                   // Almacena la ultima lectura de iluminacion en porcentaje

// INTERRUPT'S CONFIGURATION
void Init_Interrupt_INT0(void){           // Configura y habilita la interrupcion externa en RB0 (INT0)
    INTEDG0 = 1;                          // Se activa al presionar el boton
    INT0IF = 0;                           // Limpia inicialmente la bandera (sin ruido)
    INT0IE = 1;                           // Habilita la interrupcion individual INT0
    GIE = 1;                              // Habilita las interrupciones del microcontrolador
}                                         

// INTERRUPTION'S CONFIGURATION
void __interrupt() ISR(void){             // Esta a la espera del boton
    if(INT0IF == 1){                      // Verifica si la interrupcion fue provocada por el boton
        __delay_ms(30);                   // Es un delay que funciona para evitar rebotes del boton
        if(RB0 == 1){                     // Se asegura que el boton se presiono
            paro_boton = !paro_boton; // Alterna estado entre que siga la operacion (0) y paro (1)
            if(paro_boton == 1){     // Si se presiona el boton se para el motor y da el ultimo valor obtenido del sensor seleccionado
                unsigned int off_val = 4 * (PR2 + 1); // Calcula valor de 0% potencia
                DC1B1 = (off_val >> 1) & 1;           // Se manda 0V para detener motor al instante
                DC1B0 = off_val & 1;                  
                CCPR1L = (unsigned char)(off_val >> 2); 
                LED_TEMP = 0;             // Apaga LED indicador de temperatura
                LED_LUZ = 0;              // Apaga LED indicador de luz
            }                             
        }                                
        INT0IF = 0;                       // Se limpia la bandera para detectar la siguiente pulsación
    }                                    // Esto es cuano se vuelve a presionar y sigue la operacion en la que estaba
}                                        

// CONFIGURATION PORTS
void Init_Ports(void){                    // Configura entradas/salidas de sensores, LEDs, DIP switch y boton
    TRISC0 = 0;                           // Configura RC0 como salida digital para LED_TEMP
    TRISC1 = 0;                           // Configura RC1 como salida digital para LED_LUZ
    TRISC2 = 0;                           // Configura RC2 (CCP1) como salida para la senal PWM del motor
    
    TRISA0 = 1;                           // Configura RA0 (AN0) como entrada analogica para sensor LM35
    TRISA1 = 1;                           // Configura RA1 (AN1) como entrada analogica para sensor de luz

    TRISB0 = 1;                           // Configura RB0 como entrada digital para boton de interrupcion INT0
    TRISB4 = 1;                           // Configura RB4 como entrada digital para DIP switch de Luz
    TRISB5 = 1;                           // Configura RB5 como entrada digital para DIP switch de Temperatura

    LED_TEMP = 0;                         // Inicializa apagado el LED indicador de temperatura
    LED_LUZ = 0;                          // Inicializa apagado el LED indicador de luz
}                                         

// ADC MODULE
void Init_ADC_Module(void){               // Se configura el convertidor analógico-digital (ADC)
    ADFM = 1;                             // Se mandan los 10 bits del resultado hacia la derecha
    
    VCFG1 = 0;                            // Se usan el voltaje normal (0V a 5V)
    VCFG0 = 0;                            
    
    PCFG3 = 1;                            // Se deja solo AN0 y AN1 como entradas analógicas para los sensores
    PCFG2 = 1;                            // El resto (como el puerto E del LCD) como pines digitales
    PCFG1 = 0;                            
    PCFG0 = 1;                            
    
    ADCS2 = 0;                            // Se ajusta la velocidad de conversión para el cristal de 20 MHz
    ADCS1 = 1;                            // Se selecciona el reloj ADC
    ADCS0 = 0;                            
    
    ADON = 1;                             // Enciende el modulo convertidor ADC
}                                         

void CHS_Temp(void){                      // Selecciona el canal analogico AN0 (sensor de temperatura)
    CHS3 = 0;                             
    CHS2 = 0;                             
    CHS1 = 0;                             
    CHS0 = 0;                             
}                                         

void CHS_Luz(void){                       // Selecciona el canal analogico AN1 (sensor de luz)
    CHS3 = 0;                             
    CHS2 = 0;                             
    CHS1 = 0;                             
    CHS0 = 1;                             
}                                         

// PWM'S CONFIGURATION (ECCP1 + TIMER2)
void PWM_Period(void){                    // Se calcula el periodo de la señal PWM para el motor
    float PWMPeriod = 1.0 / PWM_Frequency;// Se calcula cuánto dura un pulso completo según los 8.3 kHz
    float Tosc = 1.0 / _XTAL_FREQ;        // Se calcula cuánto dura cada tick del cristal de 20 MHz
    PR2 = (unsigned char)((PWMPeriod / (4.0 * Tosc * TMR2_Prescale)) - 1.0); // Se carga a PR2
}                                         

void Init_PWM(void){                      // Se configura la salida PWM del motor y se enciende
    CCP1M3 = 1;                           // Se activa el modo PWM en el pin RC2 (configuración 1111)
    CCP1M2 = 1;                           
    CCP1M1 = 1;                           
    CCP1M0 = 1;                           
    
    T2CKPS1 = 0;                          // Se ajusta el divisor del Timer2 a 1:4
    T2CKPS0 = 1;                         
    TMR2ON = 1;                           // Se enciende el Timer2 para que empiecen a salir los pulsos
}                                         

void PWM_Duty(float duty){                // Se ajusta la velocidad del motor (0% a 100%)
    if(duty > 100.0) duty = 100.0;        // Limita el valor maximo permitido a 100%
    if(duty < 0.0)   duty = 0.0;          // Limita el valor minimo permitido a 0%
    
    // Se convierte ese porcentaje a un valor de 10 bits es de manera invertida porque el PWM trabaja activo en bajo
    PDC10bit = (unsigned int)(((100.0 - duty) / 100.0) * 4.0 * (PR2 + 1)); 
    DC1B1 = (PDC10bit >> 1) & 1;          // Se reparte los 10 bits para los registros del PWM
    DC1B0 = PDC10bit & 1;              
    CCPR1L = (unsigned char)(PDC10bit >> 2);
}                                         

// MOTORS'S UPDATE
void Update_Motor(void){   // Lee la temperatura del LM35 y ajusta la velocidad del motor
    float voltaje;          // Variable local para almacenar el voltaje convertido del LM35
    
    CHS_Temp();                           // Se conecta el ADC al canal AN0 donde esta el sensor LM35
    __delay_us(20);                      
    GO_DONE = 1;                          // Inicia la conversion analogica-digital
    while(GO_DONE);                       // Espera a que termine la conversion (GO_DONE pasa a 0)
    
    voltaje = ((ADRESH * 256.0) + ADRESL) * (5.0 / 1023.0); // Convierte lectura de 10 bits a voltaje (0-5V)
    temp_actual = (voltaje * 150.0) / 1.5; // Escala voltaje del LM35 a grados Celsius (10 mV por grado C)
    
    // Se calcula la velocidad del motor proporcional al calor entre TEMP_MIN (0%) y TEMP_MAX (100%)
    if(temp_actual <= TEMP_MIN){          // Si la temperatura es menor o igual a 20 C se mantiene el motor detenido
        velocidad_pwm = 0.0;              
    }                                     
    else if(temp_actual >= TEMP_MAX){     // Si la temperatura alcanza o supera los 30 C el motor esta a su maxima velocidad
        velocidad_pwm = 100.0;            
    }                                     
    else{                                 // Si esta entre 20 C y 60 C la velocidad del motor es proporcional
        velocidad_pwm = ((temp_actual - TEMP_MIN) / (TEMP_MAX - TEMP_MIN)) * 100.0; // Esto hace que se controle la velocidad 
    }                                     
    
    if(paro_boton == 0){             // Mientras el boton de paro no se presione el motor seguira activo
        PWM_Duty(velocidad_pwm);          
    }                                     
}                                         


void Ctrl_Temperatura(void){              // Activa el motor y muestra temperatura + la velocidad en la LCD
    LED_TEMP = 1;                         // Enciende LED indicador de modo Temperatura
    LED_LUZ = 0;                          // Apaga LED indicador de Luz 
    
    Update_Motor();                       // Lee la temperatura y ajusta la velocidad del motor
    
    Lcd_CmdWrite(ClrScreen);              
    Lcd_CmdWrite(FirstLine);              
    Message_LCD("Temperatura:");          
    Lcd_CmdWrite(SecondLine);             
    sprintf(data, "%.1fC  Vel:%.0f%%", temp_actual, velocidad_pwm); // Formatea los grados C y la velocidad
    Message_LCD(data);                    // Imprime temperatura y velocidad actual del motor en linea 2
}                                         

void Ctrl_Luz(void){                      // Se detiene el motor (0%) y muestra unicamente la luz de la LCD
    float voltaje_l;             // Variable local para voltaje y porcentaje de iluminacion
    
    LED_TEMP = 0;                         // Apaga LED indicador de modo Temperatura
    LED_LUZ = 1;                          // Enciende LED indicador de modo Luz
    
    velocidad_pwm = 0.0;                  // Asegura la velocidad en cero durante el modo iluminacion
    PWM_Duty(0.0);                        // Detiene el motor
    
    CHS_Luz();                            // Conecta el ADC al canal AN1 al sensor de luz
    __delay_us(20);                       
    GO_DONE = 1;                          // Inicia la conversion analogica-digital
    while(GO_DONE);                       // Espera a que finalice la conversion
    
    voltaje_l = ((ADRESH * 256.0) + ADRESL) * (5.0 / 1023.0); // Convierte la lectura de 10 bits a voltaje (0-5V)
    luz_actual = (voltaje_l * 100.0) / 5.0;  // Convierte el voltaje (0-5V) a porcentaje de luz (0-100%)
    
    Lcd_CmdWrite(ClrScreen);              
    Lcd_CmdWrite(FirstLine);              
    Message_LCD("Luz:");          
    Lcd_CmdWrite(SecondLine);             
    sprintf(data, "%.1f%%", luz_actual); 
    Message_LCD(data);                   
}                                         

void Msg_Error(void){                  // Muestra el mensaje cuandoel DIP switch esta en 1 (0,0)
    LED_TEMP = 0;                         // Apaga LED indicador de temperatura
    LED_LUZ = 0;                          // Apaga LED indicador de luz
    velocidad_pwm = 0.0;                  // Reinicia la variable de velocidad a cero
    PWM_Duty(0.0);                        // Mantiene el motor detenido mientras no haya seleccion de temperatura
    
    Lcd_CmdWrite(ClrScreen);              
    Lcd_CmdWrite(FirstLine);              
    Message_LCD("Error");                 
    Lcd_CmdWrite(SecondLine);             
    Message_LCD("Seleccione modo");       
    __delay_ms(600);           
}                                         

void main(void){                          
    Init_Ports();                         
    Init_Ports_LCD();                     
    Init_Variables();                     
    Init_LCD();                          
    Init_ADC_Module();                    
    PWM_Period();                         
    PWM_Duty(0.0);                 // Esto hace que al encender el PIC el motor no se encienda
    Init_PWM();                          
    Init_Interrupt_INT0();               

    Welcome_Msg();

    while(1){                             
        // Si se presiona el boton de paro pasa esto:
        if(paro_boton == 1){         
            velocidad_pwm = 0.0;          // Mantiene la variable de velocidad en cero (para el motor)
            PWM_Duty(0.0);                // Asegura que el motor permanezca detenido (0%)
            LED_TEMP = 0;                 // Mantiene apagado el LED de temperatura
            LED_LUZ = 0;                  // Mantiene apagado el LED de luz
            
            Lcd_CmdWrite(ClrScreen);      
            Lcd_CmdWrite(FirstLine);      
            
            // Muestra el ultimo valor registrado segun el modo seleccionado en el DIP switch
            if(Switch_temp == 1 && Switch_luz == 0){
                Message_LCD("PAUSA Temp:"); // Indica interrupcion activa en modo Temperatura
                Lcd_CmdWrite(SecondLine);       
                sprintf(data, "%.1fC  Vel:0%%", temp_actual); // Muestra la ultima temperatura guardada
                Message_LCD(data);              // Muestra el ultimo valor congelado en pantalla
            }                                   
            else if(Switch_temp == 0 && Switch_luz == 1){
                Message_LCD("PAUSA Luz:");  
                Lcd_CmdWrite(SecondLine);       
                sprintf(data, "%.1f%%", luz_actual); // Muestra ultima iluminacion guardada
                Message_LCD(data);              // Muestra el ultimo valor congelado en pantalla
            }                                   
            __delay_ms(250);              
        }                                
        // Al seleccionar de manera directa entre Temperatura o Luz mediante los 2 switches (1,0) (0,1)
        else{                             
            // Ambos switches en 0 (0,0) o ambos en 1 (1,1): solicita seleccionar un unico modo
            if((Switch_temp == 0 && Switch_luz == 0) || (Switch_temp == 1 && Switch_luz == 1)){
                Msg_Error();              // Muestra lo que tiene dentro de Msg_Error en la LCD
            }                             
            // Seleccion de Temperatura (RB5 == 1, RB4 == 0)
            else if(Switch_temp == 1 && Switch_luz == 0){
                Ctrl_Temperatura();       // Muestra temperatura en vivo y regula velocidad del motor por calor
                __delay_ms(400);          // Actualiza los datos cada 400 ms
            }                             
            // Seleccion de Luz (RB5 == 0, RB4 == 1)
            else if(Switch_temp == 0 && Switch_luz == 1){
                Ctrl_Luz();               // Detiene el motor (0%) y muestra porcentaje de iluminacion
                __delay_ms(400);          // Actualiza los datos cada 400 ms
            }                             
        }                                 
    }                                     
}           
