#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Combinar AddressSanitizer + UndefinedBehaviorSanitizer.
// Verificar con:
//   gcc -g -O0 -fsanitize=address,undefined -std=c11 12_asan_y_ubsan_juntos.c -o 12
//   ./12
//
// Detecta AMBOS tipos de errores en una sola ejecución.

typedef struct {
  int *datos;
  int cantidad;
  int capacidad;
} Buffer;

Buffer *buffer_crear(int capacidad) {
  Buffer *b = malloc(sizeof(Buffer));
  if (b == NULL) return NULL;
  b->datos = malloc((size_t)capacidad * sizeof(int));
  if (b->datos == NULL) { free(b); return NULL; }
  b->cantidad = 0;
  b->capacidad = capacidad;
  return b;
}

void buffer_agregar(Buffer *b, int valor) {
  // BUG (ASan): no verifica si hay espacio
  b->datos[b->cantidad] = valor;
  b->cantidad++;
}

int buffer_suma(Buffer *b) {
  int suma = 0;
  for (int i = 0; i < b->cantidad; i++) {
    suma += b->datos[i];  // BUG potencial (UBSan): overflow si valores grandes
  }
  return suma;
}

void buffer_destruir(Buffer *b) {
  if (b == NULL) return;
  free(b->datos);
  free(b);
}

int main() {
  printf("=== ASan + UBSan juntos ===\n\n");

  // Crear buffer con capacidad 3
  Buffer *buf = buffer_crear(3);
  if (buf == NULL) return 1;

  // Agregar 3 valores: OK
  buffer_agregar(buf, 100);
  buffer_agregar(buf, 200);
  buffer_agregar(buf, 300);
  printf("Buffer: %d elementos, suma = %d\n", buf->cantidad, buffer_suma(buf));

  // BUG (ASan): agregar más allá de la capacidad
  // buffer_agregar(buf, 400);  // DESCOMENTAR: heap-buffer-overflow

  // BUG (UBSan): overflow de enteros
  printf("\n--- Integer overflow ---\n");
  int grande = INT_MAX;
  // int overflow = grande + 1;  // DESCOMENTAR: signed integer overflow
  printf("INT_MAX = %d\n", grande);

  // Correcto
  buffer_destruir(buf);

  printf("\nCompila con -fsanitize=address,undefined para\n");
  printf("detectar errores de memoria Y undefined behavior.\n");
  return 0;
}

// CORRECCIONES:
// buffer_agregar: verificar b->cantidad < b->capacidad
// overflow: usar long o verificar antes de operar
