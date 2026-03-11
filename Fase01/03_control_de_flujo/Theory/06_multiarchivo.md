# Compilación Multi-Archivo

## El problema

Cuando tu programa crece, tener todo en un solo `main.c` de 500 líneas se vuelve inmanejable. La solución es separar el código en múltiples archivos.

## El patrón: `.c` + `.h`

Cada módulo de funcionalidad se divide en dos archivos:

- **`modulo.h`** (header): Contiene las **declaraciones** (prototipos de funciones, constantes, tipos). Es la "interfaz pública" del módulo. Es lo que otros archivos necesitan saber para usar tus funciones.
- **`modulo.c`** (source): Contiene las **definiciones** (el código real de las funciones). Es la implementación privada.

```c
// ─── utils.h ───
#ifndef UTILS_H
#define UTILS_H

int sumar(int a, int b);       // Prototipo (declaración)
int multiplicar(int a, int b);

#endif
```

```c
// ─── utils.c ───
#include "utils.h"  // Comillas dobles para headers propios

int sumar(int a, int b) {      // Definición (implementación)
    return a + b;
}

int multiplicar(int a, int b) {
    return a * b;
}
```

```c
// ─── main.c ───
#include <stdio.h>      // Ángulos para headers del sistema
#include "utils.h"       // Comillas para headers propios

int main() {
    printf("3 + 4 = %d\n", sumar(3, 4));
    return 0;
}
```

## `<>` vs `""`

- `#include <stdio.h>`: Busca en los directorios del **sistema** (headers de la librería estándar).
- `#include "utils.h"`: Busca **primero** en el directorio actual, luego en los del sistema.

## Include Guards

Si `main.c` incluye `utils.h` y también incluye otro header que a su vez incluye `utils.h`, el contenido se pegaría dos veces, causando errores de redefinición. Los **include guards** previenen esto:

```c
#ifndef UTILS_H     // ¿Ya se definió UTILS_H?
#define UTILS_H     // No → definirlo y continuar

// ... contenido del header ...

#endif              // Fin del guard
```

La convención del nombre es: `NOMBRE_DEL_ARCHIVO_H` en mayúsculas.

## Compilar múltiples archivos

```bash
gcc -Wall -Wextra -std=c11 main.c utils.c -o programa
```

GCC compila cada `.c` por separado a un fichero objeto (`.o`), y luego el **linker** los une en un solo ejecutable. No necesitas pasarle los `.h`: el preprocesador ya los copió dentro de cada `.c`.

## Diagrama mental

```
main.c  ──→ (incluye utils.h) ──→  main.o  ──┐
                                               ├──→ programa (ejecutable)
utils.c ──→ (incluye utils.h) ──→  utils.o  ──┘
```

Este patrón `.c + .h` es la base de **todo** proyecto profesional en C, y lo usaremos extensivamente cuando lleguemos a CMake en el módulo 10 y a las cabeceras de WebGPU (`webgpu.h`, `wgpu.h`).
