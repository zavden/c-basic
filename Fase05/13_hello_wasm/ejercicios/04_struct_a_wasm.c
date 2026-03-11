// RETO 04: Portar un programa de structs a WebAssembly
//
// Este programa funciona con gcc. Tu tarea es compilarlo con emcc
// y verificar que produce el mismo output en el navegador.
//
// Pasos:
// 1. Compilar con gcc y ejecutar:
//    gcc -Wall -std=c11 04_struct_a_wasm.c -o 04_nativo -lm
//    ./04_nativo > output_nativo.txt
//
// 2. Compilar con emcc:
//    emcc 04_struct_a_wasm.c -o 04_wasm.html -lm
//    Abrir en navegador, copiar output de la consola (F12)
//
// 3. Comparar: ¿los resultados son idénticos?
//
// 4. Verificar sizeof de los structs en ambas plataformas.
//    ¿Son iguales? ¿Por qué podrían diferir?
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
  float x, y, z;
} Vec3;

typedef struct {
  char nombre[20];
  Vec3 posicion;
  Vec3 color;
  float radio;
} Esfera;

float vec3_distancia(Vec3 a, Vec3 b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  float dz = b.z - a.z;
  return sqrtf(dx * dx + dy * dy + dz * dz);
}

float esfera_volumen(const Esfera *e) {
  float pi = acosf(-1.0f);
  return (4.0f / 3.0f) * pi * e->radio * e->radio * e->radio;
}

int esferas_colisionan(const Esfera *a, const Esfera *b) {
  float dist = vec3_distancia(a->posicion, b->posicion);
  return dist < (a->radio + b->radio);
}

void esfera_imprimir(const Esfera *e) {
  printf("  %-12s pos=(%.1f,%.1f,%.1f) color=(%.1f,%.1f,%.1f) r=%.1f vol=%.2f\n",
         e->nombre,
         e->posicion.x, e->posicion.y, e->posicion.z,
         e->color.x, e->color.y, e->color.z,
         e->radio, esfera_volumen(e));
}

int main() {
  printf("=== Structs: nativo vs Wasm ===\n\n");

  printf("sizeof(Vec3)   = %zu\n", sizeof(Vec3));
  printf("sizeof(Esfera) = %zu\n\n", sizeof(Esfera));

  Esfera escena[] = {
    {"Sol",     {0, 0, 0},      {1.0f, 0.9f, 0.0f}, 5.0f},
    {"Tierra",  {10, 0, 0},     {0.2f, 0.5f, 1.0f}, 1.0f},
    {"Luna",    {11.5f, 0, 0},  {0.7f, 0.7f, 0.7f}, 0.3f},
    {"Marte",   {15, 0, 0},     {0.8f, 0.3f, 0.1f}, 0.8f},
    {"Jupiter", {30, 0, 0},     {0.9f, 0.7f, 0.5f}, 4.0f},
  };
  int n = sizeof(escena) / sizeof(escena[0]);

  printf("--- Escena ---\n");
  for (int i = 0; i < n; i++) {
    esfera_imprimir(&escena[i]);
  }

  printf("\n--- Distancias ---\n");
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      float dist = vec3_distancia(escena[i].posicion, escena[j].posicion);
      int col = esferas_colisionan(&escena[i], &escena[j]);
      printf("  %s ↔ %s: %.2f %s\n",
             escena[i].nombre, escena[j].nombre,
             dist, col ? "[COLISION!]" : "");
    }
  }

  printf("\n--- Volumen total ---\n");
  float vol_total = 0;
  for (int i = 0; i < n; i++) {
    vol_total += esfera_volumen(&escena[i]);
  }
  printf("  %.2f unidades cubicas\n", vol_total);

  return 0;
}

// TODO: Responde aquí:
// 1. ¿El output es idéntico en ambas plataformas? ___
// 2. ¿sizeof(Vec3) es igual? ___
// 3. ¿sizeof(Esfera) es igual? ___
// 4. Si hay diferencias en sizeof, ¿a qué se deben? ___
