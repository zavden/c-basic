# Compilación Separada: Headers y Archivos Objeto

## ¿Por qué separar archivos?

Un programa de 5000 líneas en un solo `main.c` es inmanejable. La solución:

```
mi_proyecto/
├── main.c        ← Punto de entrada (main)
├── vector.c      ← Implementación de funciones de vectores
├── vector.h      ← Declaraciones (interfaz pública)
├── color.c       ← Implementación de funciones de colores
└── color.h       ← Declaraciones
```

## El header (.h): la interfaz pública

Un `.h` declara **qué existe** sin implementar **cómo funciona**:

```c
// vector.h
#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    float x, y, z;
} Vec3;

Vec3 vec3_crear(float x, float y, float z);
Vec3 vec3_sumar(Vec3 a, Vec3 b);
float vec3_longitud(Vec3 v);

#endif // VECTOR_H
```

## El source (.c): la implementación

```c
// vector.c
#include "vector.h"
#include <math.h>

Vec3 vec3_crear(float x, float y, float z) {
    return (Vec3){x, y, z};
}

Vec3 vec3_sumar(Vec3 a, Vec3 b) {
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

float vec3_longitud(Vec3 v) {
    return sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
}
```

## El main: usa los headers

```c
// main.c
#include <stdio.h>
#include "vector.h"

int main() {
    Vec3 a = vec3_crear(1, 2, 3);
    Vec3 b = vec3_crear(4, 5, 6);
    Vec3 c = vec3_sumar(a, b);
    printf("Longitud: %f\n", vec3_longitud(c));
    return 0;
}
```

## Header guards: `#ifndef`

Sin guards, si dos archivos incluyen el mismo header, el compilador ve las declaraciones dos veces y da error:

```c
#ifndef VECTOR_H       // Si VECTOR_H no está definido...
#define VECTOR_H       // Definirlo (para la próxima vez)

// ... contenido del header ...

#endif // VECTOR_H     // Fin del bloque
```

Alternativa moderna (no estándar pero soportada por GCC/Clang):
```c
#pragma once
```

## `#include ""` vs `#include <>`

```c
#include <stdio.h>     // Busca en directorios del sistema (/usr/include)
#include "vector.h"    // Busca primero en el directorio actual
```

## El proceso de compilación

```
1. Preprocesador: resuelve #include, #define, #ifdef
   gcc -E main.c  →  main.i (código expandido)

2. Compilador: convierte C a ensamblador
   gcc -S main.c  →  main.s

3. Ensamblador: convierte a código objeto
   gcc -c main.c  →  main.o (binario, no ejecutable)

4. Enlazador (linker): une todos los .o en un ejecutable
   gcc main.o vector.o color.o -o programa
```

## Conexión con WebGPU

Los proyectos de WebGPU separan el código en múltiples archivos:
- `main.c` — setup y loop principal
- `renderer.c/.h` — funciones de renderizado
- `shader_loader.c/.h` — cargar shaders desde disco
- `pipeline.c/.h` — crear pipelines gráficos

Entender compilación separada es esencial para trabajar con estas APIs.
