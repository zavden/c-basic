#include <stdio.h>

int main() {
  // PELIGRO: un puntero sin inicializar contiene BASURA.
  // Apunta a una dirección ALEATORIA de una ejecución anterior.

  // === LO QUE NUNCA DEBES HACER ===
  // int *ptr;         // Sin inicializar: basura
  // *ptr = 42;        // CRASH probable (o peor: corrompe datos silenciosamente)
  // printf("%d", *ptr); // Lee de una dirección aleatoria: basura o crash

  // === DEMOSTRACIÓN SEGURA ===
  // No desreferenciamos el puntero, solo mostramos su dirección para
  // ver que contiene un valor aleatorio.
  int *ptr_basura;  // Declarado pero NO inicializado

  // SOLO imprimimos la dirección (NO desreferenciamos)
  // Esto es seguro: no accedemos a la memoria apuntada.
  printf("=== Puntero sin inicializar ===\n");
  printf("ptr_basura contiene la direccion: %p\n", (void *)ptr_basura);
  printf("(Es una direccion ALEATORIA, basura de la ejecucion anterior)\n");
  printf("Si hicieramos *ptr_basura, podria:\n");
  printf("  1. Causar Segmentation Fault (crash)\n");
  printf("  2. Leer basura de esa direccion\n");
  printf("  3. Corromper datos de otra variable silenciosamente\n");
  printf("  -> Los tres casos son COMPORTAMIENTO INDEFINIDO\n");

  // === LO QUE SÍ DEBES HACER ===
  printf("\n=== Buenas practicas ===\n");

  // Opción 1: Inicializar a NULL
  int *ptr_seguro = NULL;
  printf("ptr_seguro = %p (inicializado a NULL)\n", (void *)ptr_seguro);

  // Opción 2: Inicializar apuntando a una variable
  int valor = 42;
  int *ptr_valido = &valor;
  printf("ptr_valido = %p -> *ptr_valido = %d\n", (void *)ptr_valido,
         *ptr_valido);

  // La regla es simple:
  // SIEMPRE inicializa un puntero al declararlo.
  // Si no tienes a dónde apuntar todavía, usa NULL.
  // Así, al menos un segfault te avisa del error en vez de corromper datos.

  return 0;
}
