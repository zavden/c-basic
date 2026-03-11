// RETO 05: Mini-proyecto completo para WebAssembly
//
// Escribe un programa que haga algo interesante y que compile
// con AMBOS targets (gcc y emcc). Tu programa debe:
//
// REQUISITOS:
// 1. Usar al menos un struct con typedef
// 2. Usar malloc/free (memoria dinámica)
// 3. Tener al menos 3 funciones además de main
// 4. Producir output legible con printf
// 5. Compilar limpio con: gcc -Wall -Wextra -Wpedantic -std=c11
// 6. Compilar con: emcc -O2 ... -o mini.html
// 7. Producir el MISMO resultado en ambas plataformas
//
// IDEAS:
// - Calculadora de matrices (suma, multiplicación)
// - Generador de fractales (imprimir ASCII art)
// - Simulador de sistema solar simplificado
// - Analizador de estadísticas de un array
// - Codificador/decodificador Caesar cipher
//
// ENTREGABLES:
// 1. Tu archivo .c completo
// 2. Capturas o texto del output nativo
// 3. Capturas o texto del output en el navegador
// 4. Responder: ¿hay alguna diferencia? ¿por qué?
//
// PLANTILLA (modifica todo lo que quieras):

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: Define tu struct aquí
typedef struct {
  // ...
  int placeholder;
} MiStruct;

// TODO: Implementa al menos 3 funciones
void funcion_1(void) {
  printf("  TODO: implementar funcion_1\n");
}

void funcion_2(void) {
  printf("  TODO: implementar funcion_2\n");
}

void funcion_3(void) {
  printf("  TODO: implementar funcion_3\n");
}

int main() {
  printf("=== Mini-proyecto Wasm ===\n\n");

  // Detección de plataforma
#ifdef __EMSCRIPTEN__
  printf("Ejecutando en: WebAssembly (navegador)\n\n");
#else
  printf("Ejecutando en: Nativo (terminal)\n\n");
#endif

  // TODO: Usa malloc para crear datos dinámicos
  MiStruct *datos = malloc(sizeof(MiStruct));
  if (datos == NULL) {
    fprintf(stderr, "Error de memoria\n");
    return 1;
  }

  // TODO: Llama a tus funciones
  funcion_1();
  funcion_2();
  funcion_3();

  // TODO: Imprime resultados interesantes

  free(datos);

  printf("\nPrograma terminado correctamente.\n");
  return 0;
}

// NOTAS DE IMPLEMENTACIÓN:
// Describe aquí qué hace tu programa:
// ___
