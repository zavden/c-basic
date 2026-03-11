// RETO 05: Simular el Patrón Descriptor de WebGPU
// Enunciado: Crea un sistema simplificado que simule cómo WebGPU usa structs
// anidados con designated initializers para configurar objetos.
//
// REQUISITOS:
// - typedef enum TextureFormat con: FORMAT_RGBA8, FORMAT_BGRA8, FORMAT_DEPTH24.
// - typedef enum TextureUsage con flags combinables:
//   USAGE_RENDER = 1, USAGE_SAMPLE = 2, USAGE_COPY_SRC = 4, USAGE_COPY_DST = 8.
// - typedef struct TextureSize con: width (int), height (int), depth (int).
// - typedef struct TextureDescriptor con: label (const char*), size (TextureSize),
//   format (TextureFormat), usage (int, para combinar flags), mip_levels (int).
// - Función texture_create(const TextureDescriptor *desc) que imprima la configuración
//   y retorne un int simulando un "handle" (simplemente un contador incremental).
// - Función usage_to_string que imprima los flags activos.
// - En main: crear 3 "texturas" con distintas configuraciones usando designated
//   initializers. Demostrar campos omitidos (= 0).
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// Este ejercicio te prepara directamente para leer/escribir código de WebGPU.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

// TODO: Define los enums y structs

// TODO: Implementa texture_create

// TODO: Implementa usage_to_string

int main() {
  // TODO: Crear 3 texturas con designated initializers
  return 0;
}
