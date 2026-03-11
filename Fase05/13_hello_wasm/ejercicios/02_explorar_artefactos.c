// RETO 02: Explorar los artefactos generados por emcc
//
// Tu tarea:
// 1. Compilar este archivo en los 3 modos de salida:
//    emcc 02_explorar_artefactos.c -o 02_full.html       # HTML completo
//    emcc 02_explorar_artefactos.c -o 02_module.js        # Solo JS+Wasm
//    emcc 02_explorar_artefactos.c -o 02_standalone.wasm   # Solo Wasm
//
// 2. Listar los archivos generados en cada caso:
//    ls -lh 02_full.* 02_module.* 02_standalone.*
//
// 3. Comparar tamaños de los .wasm:
//    ¿Son iguales? ¿Por qué podrían ser distintos?
//
// 4. (Opcional) Si tienes wabt instalado:
//    wasm-objdump -x 02_full.wasm | grep Export
//    → ¿Qué funciones se exportan?
//
// 5. Compilar con optimización y comparar tamaños:
//    emcc -Os 02_explorar_artefactos.c -o 02_opt.html
//    ls -lh 02_full.wasm 02_opt.wasm
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <string.h>

typedef struct {
  char nombre[30];
  int puntos;
  float promedio;
} Jugador;

void jugador_imprimir(const Jugador *j) {
  printf("  %-20s %4d pts  (%.1f avg)\n", j->nombre, j->puntos, j->promedio);
}

int comparar_puntos(const Jugador *a, const Jugador *b) {
  return b->puntos - a->puntos;
}

void ordenar_jugadores(Jugador *arr, int n) {
  // Bubble sort simple
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (comparar_puntos(&arr[j], &arr[j + 1]) > 0) {
        Jugador temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

int main() {
  printf("=== Explorar artefactos de emcc ===\n\n");

  Jugador tabla[] = {
    {"Alice", 1500, 75.0f},
    {"Bob", 2300, 82.5f},
    {"Carol", 1800, 90.0f},
    {"Dave", 3100, 88.0f},
    {"Eve", 2700, 95.5f},
  };
  int n = sizeof(tabla) / sizeof(tabla[0]);

  printf("--- Tabla original ---\n");
  for (int i = 0; i < n; i++) jugador_imprimir(&tabla[i]);

  ordenar_jugadores(tabla, n);

  printf("\n--- Ordenado por puntos ---\n");
  for (int i = 0; i < n; i++) {
    printf("  #%d ", i + 1);
    jugador_imprimir(&tabla[i]);
  }

  printf("\nsizeof(Jugador) = %zu bytes\n", sizeof(Jugador));

  return 0;
}

// TODO: Responde aquí:
// 1. Archivos generados en modo HTML: ___
// 2. Archivos generados en modo JS: ___
// 3. Archivos generados en modo Wasm: ___
// 4. ¿Los .wasm son del mismo tamaño? ___
// 5. ¿Cuánto se reduce con -Os? ___
