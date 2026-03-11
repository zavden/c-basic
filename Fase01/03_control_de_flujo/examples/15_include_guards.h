// Este es un archivo HEADER (.h).
// Contiene DECLARACIONES (prototipos), no definiciones (código).
// Los include guards evitan que se incluya dos veces en la misma compilación.

#ifndef INCLUDE_GUARDS_H
#define INCLUDE_GUARDS_H

// Constantes del módulo
#define MATEMATICAS_VERSION 1
#define PI_APROX 3.14159

// Prototipos de funciones (la implementación está en 15_include_guards.c)
int sumar(int a, int b);
int restar(int a, int b);
double area_circulo(double radio);

#endif // INCLUDE_GUARDS_H
