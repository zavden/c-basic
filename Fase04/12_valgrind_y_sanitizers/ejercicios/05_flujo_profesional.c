// RETO 05: Aplicar el flujo profesional completo
//
// Este programa simula un sistema de partículas para un motor gráfico.
// Tiene 5 BUGS que debes encontrar y corregir usando TODAS las herramientas:
//
// FLUJO:
// 1. Compilar limpio: gcc -g -O0 -Wall -Wextra -Wpedantic -std=c11 05_flujo_profesional.c -o 05 -lm
//    → Corregir cualquier warning
// 2. Ejecutar con ASan+UBSan: gcc -g -O0 -fsanitize=address,undefined ... -o 05_san -lm
//    → Encontrar errores de memoria y UB
// 3. Ejecutar con Valgrind: valgrind --leak-check=full --track-origins=yes ./05
//    → Encontrar leaks y valores no inicializados
// 4. Si necesitas más detalle: usar GDB
// 5. Corregir TODO y re-verificar hasta: 0 errores, 0 leaks
//
// BUGS: hay 5, de distintos tipos (leak, overflow, invalid access, uninit, lógico)

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  float x, y;
  float vx, vy;
  float vida;  // 0.0 = muerta, 1.0 = nueva
} Particula;

typedef struct {
  Particula *particulas;
  int cantidad;
  int capacidad;
  int activas;
  float gravedad;
} SistemaParticulas;

SistemaParticulas *sistema_crear(int capacidad) {
  SistemaParticulas *s = malloc(sizeof(SistemaParticulas));
  if (s == NULL) return NULL;

  s->particulas = malloc((size_t)capacidad * sizeof(Particula));
  if (s->particulas == NULL) {
    free(s);
    return NULL;
  }
  s->cantidad = 0;
  s->capacidad = capacidad;
  s->activas = 0;
  s->gravedad = -9.81f;

  return s;
}

void sistema_destruir(SistemaParticulas *s) {
  if (s == NULL) return;
  // BUG 1: ¿se libera todo?
  free(s);
}

int sistema_emitir(SistemaParticulas *s, float x, float y, float vx, float vy) {
  if (s->cantidad >= s->capacidad) return -1;

  Particula *p = &s->particulas[s->cantidad];
  p->x = x;
  p->y = y;
  p->vx = vx;
  p->vy = vy;
  p->vida = 1.0f;

  s->cantidad++;
  s->activas++;
  return 0;
}

void sistema_actualizar(SistemaParticulas *s, float dt) {
  for (int i = 0; i <= s->cantidad; i++) {  // BUG 2: off-by-one
    Particula *p = &s->particulas[i];
    if (p->vida <= 0.0f) continue;

    p->vy += s->gravedad * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->vida -= 0.1f * dt;

    if (p->vida <= 0.0f) {
      s->activas--;
    }
  }
}

float sistema_energia(SistemaParticulas *s) {
  int suma = 0;  // BUG 3: debería ser float
  for (int i = 0; i < s->cantidad; i++) {
    Particula *p = &s->particulas[i];
    if (p->vida > 0.0f) {
      float vel2 = p->vx * p->vx + p->vy * p->vy;
      suma += (int)vel2;  // BUG 3: trunca a entero, pierde precisión
    }
  }
  return (float)suma;
}

void sistema_imprimir(const SistemaParticulas *s) {
  printf("Sistema: %d/%d particulas (%d activas)\n",
         s->cantidad, s->capacidad, s->activas);
  for (int i = 0; i < s->cantidad; i++) {
    const Particula *p = &s->particulas[i];
    if (p->vida > 0.0f) {
      printf("  [%d] pos=(%.2f,%.2f) vel=(%.2f,%.2f) vida=%.2f\n",
             i, p->x, p->y, p->vx, p->vy, p->vida);
    }
  }
}

int main() {
  printf("=== Flujo profesional: sistema de particulas ===\n\n");

  SistemaParticulas *sistema = sistema_crear(100);
  if (sistema == NULL) return 1;

  // Emitir partículas
  sistema_emitir(sistema, 0.0f, 0.0f, 1.0f, 5.0f);
  sistema_emitir(sistema, 0.0f, 0.0f, -1.0f, 4.0f);
  sistema_emitir(sistema, 0.0f, 0.0f, 0.5f, 6.0f);

  printf("--- Estado inicial ---\n");
  sistema_imprimir(sistema);

  // Simular 5 pasos
  float dt = 0.016f;  // ~60 FPS
  for (int frame = 0; frame < 5; frame++) {
    sistema_actualizar(sistema, dt);
  }

  printf("\n--- Despues de 5 frames ---\n");
  sistema_imprimir(sistema);
  printf("Energia total: %.2f\n", sistema_energia(sistema));

  // BUG 4: crear sistema temporal y no destruirlo
  SistemaParticulas *temp = sistema_crear(10);
  sistema_emitir(temp, 0, 0, 1, 1);
  printf("\nSistema temporal: %d particulas\n", temp->cantidad);
  // Falta: sistema_destruir(temp)

  // Limpiar
  sistema_destruir(sistema);

  // BUG 5: variable no inicializada
  int resultado;
  if (sistema == NULL) {  // sistema ya fue destruido, puntero es dangling
    resultado = 0;
  }
  printf("Resultado: %d\n", resultado);  // Puede no estar inicializado

  printf("\n=== Fin ===\n");
  printf("Usa ASan+UBSan y Valgrind para encontrar los 5 bugs.\n");
  return 0;
}

// TODO: Correcciones:
// Bug 1: ___
// Bug 2: ___
// Bug 3: ___
// Bug 4: ___
// Bug 5: ___
