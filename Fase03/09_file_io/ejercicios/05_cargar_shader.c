// RETO 05: Cargar shader desde archivo (patrón WebGPU)
// Enunciado: Implementa la función leer_archivo que carga un archivo completo
// a memoria, y úsala para "cargar un shader WGSL" (simulado).
//
// REQUISITOS:
// - Función char *leer_archivo(const char *ruta, long *tamano) que:
//   1. Abra el archivo con fopen("rb").
//   2. Obtenga el tamaño con fseek/ftell.
//   3. Reserve memoria con malloc (tamaño + 1 para \0).
//   4. Lea todo con fread.
//   5. Ponga \0 al final.
//   6. Cierre el archivo.
//   7. Retorne el buffer (el llamante hace free) o NULL si hay error.
// - Crear un archivo de prueba que simule un shader WGSL.
// - Usar leer_archivo para cargarlo.
// - Simular pasar el contenido a una API de WebGPU (solo imprimir un struct
//   con el campo .code apuntando al string cargado).
// - Liberar la memoria.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// Este ejercicio te prepara directamente para cargar shaders en WebGPU.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>

// TODO: Implementa leer_archivo

// TODO: Define un struct simulando WGPUShaderDescriptor
//   typedef struct { const char *code; long code_size; } ShaderDescriptor;

int main() {
  // TODO: Crear archivo de prueba con contenido WGSL simulado
  // TODO: Cargar con leer_archivo
  // TODO: Crear ShaderDescriptor apuntando al contenido
  // TODO: Imprimir el "descriptor"
  // TODO: Liberar memoria
  return 0;
}
