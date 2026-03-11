#include <stdio.h>
#include <math.h>

// Structs en Wasm: funcionan exactamente igual que en C nativo.
//
// Compilar nativo: gcc -Wall -std=c11 05_structs_en_wasm.c -o 05 -lm
// Compilar wasm:   emcc 05_structs_en_wasm.c -o 05.html -lm
//
// En Wasm, los structs se almacenan en la memoria lineal
// con el mismo layout que en C nativo (mismos offsets, mismo padding).

typedef struct {
  float x, y;
} Vec2;

typedef struct {
  char nombre[20];
  Vec2 posicion;
  Vec2 velocidad;
  float masa;
} Particula;

Vec2 vec2_sumar(Vec2 a, Vec2 b) {
  return (Vec2){a.x + b.x, a.y + b.y};
}

Vec2 vec2_escalar(Vec2 v, float s) {
  return (Vec2){v.x * s, v.y * s};
}

float vec2_longitud(Vec2 v) {
  return sqrtf(v.x * v.x + v.y * v.y);
}

void particula_imprimir(const Particula *p) {
  printf("  %s: pos=(%.2f, %.2f) vel=(%.2f, %.2f) masa=%.1f\n",
         p->nombre, p->posicion.x, p->posicion.y,
         p->velocidad.x, p->velocidad.y, p->masa);
}

void particula_actualizar(Particula *p, float dt) {
  // pos += vel * dt
  Vec2 desplazamiento = vec2_escalar(p->velocidad, dt);
  p->posicion = vec2_sumar(p->posicion, desplazamiento);
}

int main() {
  printf("=== Structs en WebAssembly ===\n\n");

  // Tamaños (pueden diferir ligeramente entre plataformas)
  printf("sizeof(Vec2) = %zu bytes\n", sizeof(Vec2));
  printf("sizeof(Particula) = %zu bytes\n\n", sizeof(Particula));

  // Crear partículas
  Particula sistema[] = {
    {"Electron", {0.0f, 0.0f}, {1.5f, 2.0f}, 0.001f},
    {"Proton",   {5.0f, 3.0f}, {-0.5f, 1.0f}, 1.0f},
    {"Neutron",  {2.0f, 7.0f}, {0.3f, -1.2f}, 1.0f},
  };
  int n = sizeof(sistema) / sizeof(sistema[0]);

  printf("--- Estado inicial ---\n");
  for (int i = 0; i < n; i++) {
    particula_imprimir(&sistema[i]);
  }

  // Simular 5 pasos
  float dt = 0.1f;
  for (int step = 0; step < 5; step++) {
    for (int i = 0; i < n; i++) {
      particula_actualizar(&sistema[i], dt);
    }
  }

  printf("\n--- Despues de 5 pasos (dt=%.1f) ---\n", dt);
  for (int i = 0; i < n; i++) {
    particula_imprimir(&sistema[i]);
  }

  // Distancia entre partículas
  printf("\n--- Distancias ---\n");
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      Vec2 diff = {
        sistema[j].posicion.x - sistema[i].posicion.x,
        sistema[j].posicion.y - sistema[i].posicion.y,
      };
      float dist = vec2_longitud(diff);
      printf("  %s ↔ %s: %.4f\n",
             sistema[i].nombre, sistema[j].nombre, dist);
    }
  }

  return 0;
}
