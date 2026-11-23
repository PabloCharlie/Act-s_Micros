#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

#include <xc.h> // include processor files - each processor file is guarded.  
#include <stdio.h>

#ifndef Library_control_solar
#define Library_control_solar

#include <xc.h>
#include <stdio.h>

// PINES DE CONTROL LCD (Puerto E)
#define RS      RE0  // Pin RE0: Selección de registro (0 = Comando, 1 = Dato)
#define RW      RE1  // Pin RE1: Lectura/Escritura (0 = Escritura / GND)
#define EN      RE2  // Pin RE2: Habilitación (Enable)

// PUERTO DE DATOS LCD (Puerto D)
#define LCD_Port PORTD // Bus de datos conectado al Puerto D
#define LCD_Tris TRISD // Configuración I/O del Puerto D

// CONSTANTES Y RETARDOS
#define Delay_LCD   20   // Retardo para el pin ENABLE (ms)
#define Delay_Shift 100  
#define Delay_Auto  500  
#define Delay_LED   200  

// COMANDOS PARA LA PANTALLA LCD
#define ClrScreen     0x01 // Limpiar pantalla
#define ReturnHome    0x02 // Retornar cursor al inicio
#define DecCursor     0x04 // Decrementar cursor (izquierda)
#define IncCursor     0x06 // Incrementar cursor (derecha)
#define ShiftRight    0x05 // Desplazar pantalla a la derecha
#define ShiftLeft     0x07 // Desplazar pantalla a la izquierda
#define DispOFFCurOFF 0x08 // Pantalla OFF, Cursor OFF
#define DispOFFCurON  0x0A // Pantalla OFF, Cursor ON
#define DispONCurOFF  0x0C // Pantalla ON, Cursor OFF
#define DispONCurBk   0x0E // Pantalla ON, Cursor parpadeando
#define DispOFFCurBk  0x0F // Pantalla OFF, Cursor parpadeando
#define ShiftCurLeft  0x10 // Mover cursor a la izquierda
#define ShiftCurRight 0x14 // Mover cursor a la derecha
#define ShiftDispLeft 0x18 // Desplazar todo el display a la izquierda
#define ShiftDispRight 0x1C // Desplazar todo el display a la derecha
#define FirstLine     0x80 // Inicio de la primera línea (0x80)
#define SecondLine    0xC0 // Inicio de la segunda línea (0xC0)
#define TwoLines57Mat 0x38 // Modo 8 bits, 2 líneas, matriz 5x7

// INICIALIZACIÓN DE PUERTOS PARA LA LCD
void Init_Ports_LCD(){
    TRISE0 = 0;   // RE0 como salida (RS)
    TRISE1 = 0;   // RE1 como salida (RW)
    TRISE2 = 0;   // RE2 como salida (EN)
    
    LCD_Tris = 0; // Todo el Puerto D como salida (Bus de datos D0-D7)
    LCD_Port = 0; // Limpia el bus de datos
    LATE = 0;     // Limpia salidas del Puerto E
}

// INICIALIZACIÓN DE VARIABLES Y PUERTOS
void Init_Variables(){
    LCD_Port = 0; // Limpia buffer del Puerto D
    PORTE = 0;    // Limpia el Puerto E
}

// ENVÍO DE COMANDOS A LA LCD
void Lcd_CmdWrite(unsigned char c){
    LCD_Port = c; // Coloca el código de comando en el bus de datos
    RS = 0;       // RS = 0 (Modo Comando)
    RW = 0;       // RW = 0 (Modo Escritura)
    EN = 1;       // Pulso de Enable en alto
    __delay_ms(Delay_LCD);
    EN = 0;       // Pulso de Enable en bajo (Envío completado)
}

// ENVÍO DE DATOS / CARACTERES A LA LCD
void Lcd_DataWrite(unsigned char d){
    LCD_Port = d; // Coloca el carácter ASCII en el bus de datos
    RS = 1;       // RS = 1 (Modo Dato)
    RW = 0;       // RW = 0 (Modo Escritura)
    EN = 1;       // Pulso de Enable en alto
    __delay_ms(Delay_LCD);
    EN = 0;       // Pulso de Enable en bajo (Envío completado)
}

// DESPLIEGUE DE CADENAS DE TEXTO
void Message_LCD(unsigned char *s){
    while(*s){
        Lcd_DataWrite(*s++);
    }
}

// INICIALIZACIÓN DE LA LCD
void Init_LCD(){
    Lcd_CmdWrite(TwoLines57Mat);
    Lcd_CmdWrite(DispONCurOFF);
    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(FirstLine);
}

// MENSAJE DE BIENVENIDA
void Welcome_Msg(){
    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(FirstLine);
    Message_LCD("Act 3");
    Lcd_CmdWrite(SecondLine);
    Message_LCD("Ctrl Solar Motor");
    __delay_ms(1000);
    
    Lcd_CmdWrite(ClrScreen);
    Lcd_CmdWrite(FirstLine);
    Message_LCD("Pablito Oli");
    Lcd_CmdWrite(SecondLine);
    Message_LCD("Gro :)");
    __delay_ms(1000);
    
    Lcd_CmdWrite(ClrScreen);
    __delay_ms(500);
}

#endif


#ifdef	__cplusplus

#endif



#ifdef	__cplusplus

#endif 

#endif
