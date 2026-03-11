#include <stdio.h>
#include <limits.h>
#include <float.h>

// Los tipos de C funcionan igual en Wasm.
//
// Compilar nativo: gcc -Wall -std=c11 02_variables_y_tipos.c -o 02
// Compilar wasm:   emcc 02_variables_y_tipos.c -o 02.html
//
// Wasm tiene 4 tipos nativos: i32, i64, f32, f64.
// Los tipos de C se mapean a estos:
//   int    → i32
//   long   → i32 (¡en Wasm, long es 32 bits por defecto!)
//   float  → f32
//   double → f64
//   char   → i32 (se usa un entero, solo se usa el byte bajo)

int main() {
  printf("=== Tipos de C en WebAssembly ===\n\n");

  // Enteros
  int entero = 42;
  unsigned int sin_signo = 4294967295U;
  short corto = 32767;

  printf("int:      %d (sizeof=%zu)\n", entero, sizeof(int));
  printf("unsigned: %u (sizeof=%zu)\n", sin_signo, sizeof(unsigned int));
  printf("short:    %d (sizeof=%zu)\n", corto, sizeof(short));

  // NOTA: sizeof(long) puede ser diferente en Wasm vs nativo
  long largo = 2147483647L;
  printf("long:     %ld (sizeof=%zu) ← puede diferir de nativo!\n",
         largo, sizeof(long));

  // Flotantes
  float decimal = 3.14159f;
  double preciso = 2.718281828459045;
  printf("\nfloat:    %f (sizeof=%zu)\n", decimal, sizeof(float));
  printf("double:   %.15f (sizeof=%zu)\n", preciso, sizeof(double));

  // Caracteres
  char letra = 'A';
  printf("\nchar:     '%c' (ASCII %d, sizeof=%zu)\n",
         letra, letra, sizeof(char));

  // Punteros: en Wasm son de 32 bits (offsets en memoria lineal)
  int *ptr = &entero;
  printf("\nPuntero:  %p (sizeof=%zu) ← 4 bytes en Wasm (32-bit)\n",
         (void *)ptr, sizeof(int *));

  // Límites
  printf("\nLimites en esta plataforma:\n");
  printf("  INT_MAX  = %d\n", INT_MAX);
  printf("  INT_MIN  = %d\n", INT_MIN);
  printf("  FLT_MAX  = %e\n", FLT_MAX);
  printf("  DBL_MAX  = %e\n", DBL_MAX);

  return 0;
}
