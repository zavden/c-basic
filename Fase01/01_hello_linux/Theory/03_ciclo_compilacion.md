# El Ciclo de Compilación de C

Cuando escribes `gcc programa.c -o programa`, pasan 4 cosas enormes bajo el capó. No compila directamente a binario mágico; es un proceso (pipeline) con etapas. Es vital entender esto ahora para WebAssembly y CMake despues.

## Etapa 1: Preprocesador (Pre-processor)
Antes de siquiera mirar la sintaxis de C, hay un programa que barre las líneas que empiezan por el símbolo de numeral `#` (como `#include <stdio.h>`).
Este programa **copia y pega** en texto plano todo el contenido de `stdio.h` directo en tu archivo, y reemplaza los macros.
*Para ver esta fase, compilas con: `gcc -E programa.c`*

## Etapa 2: Compilación de verdad (Compiler)
Toma el código fuente "expandido" de la Etapa 1, y lo traduce no a binario, sino a código de **ensamblador (Assembly)** específico de tu procesador (ej. arquitectura x86_64 o ARM). El código son instrucciones crudas como `MOV, PUSH, ADD`.
*Para ver esta fase, compilas con: `gcc -S programa.c`*

## Etapa 3: Ensamblado (Assembler)
Toma el archivo de ensamblador y lo traduce a código máquina (lenguaje de máquina puro, binario, inentendible por humanos). Crea un **Fichero Objeto** (`.o`). Aún no se puede ejecutar por sí solo, le faltan piezas (como saber dónde está en la RAM el código de `printf`).
*Para ver esta fase, compilas con: `gcc -c programa.c`*

## Etapa 4: Enlazado (Linker)
Toma tu fichero objeto (`.o`) y lo conecta ("linkea") con piezas externas que el código necesita, como la librería estándar de C (libc) que tiene el código binario real de la función `printf`. Resulta de esta conexión el archivo ejecutable (`programa`).
*Este es el final, `gcc programa.c -o programa`.*
