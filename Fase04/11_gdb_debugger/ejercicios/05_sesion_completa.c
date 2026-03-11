// RETO 05: Sesión completa de depuración
//
// Este programa simula un mini-sistema de gestión de tareas.
// Tiene 4 BUGS que causan distintos tipos de problemas:
//   - Un segfault
//   - Un resultado incorrecto
//   - Un memory leak
//   - Un bucle infinito (en una función que NO se llama desde main;
//     descoméntala cuando hayas corregido los otros 3)
//
// Tu tarea:
// 1. Compilar con: gcc -g -O0 -Wall -Wextra -std=c11 05_sesion_completa.c -o 05
// 2. Ejecutar en GDB y usar todo lo aprendido:
//    - bt para segfaults
//    - print/display para bugs lógicos
//    - watch para rastrear cambios
//    - breakpoints condicionales
// 3. Corregir TODOS los bugs
// 4. Verificar que el output es correcto

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITULO 50
#define MAX_TAREAS 100

typedef enum {
  PENDIENTE,
  EN_PROGRESO,
  COMPLETADA,
} Estado;

typedef struct {
  char titulo[MAX_TITULO];
  int prioridad;  // 1 = alta, 2 = media, 3 = baja
  Estado estado;
} Tarea;

typedef struct {
  Tarea *tareas;
  int cantidad;
  int capacidad;
} GestorTareas;

const char *estado_str(Estado e) {
  switch (e) {
    case PENDIENTE: return "Pendiente";
    case EN_PROGRESO: return "En progreso";
    case COMPLETADA: return "Completada";
    default: return "Desconocido";
  }
}

GestorTareas *gestor_crear(int capacidad) {
  GestorTareas *g = malloc(sizeof(GestorTareas));
  if (g == NULL) return NULL;
  g->tareas = malloc((size_t)capacidad * sizeof(Tarea));
  if (g->tareas == NULL) {
    free(g);
    return NULL;
  }
  g->cantidad = 0;
  g->capacidad = capacidad;
  return g;
}

int gestor_agregar(GestorTareas *g, const char *titulo, int prioridad) {
  if (g->cantidad >= g->capacidad) return -1;
  Tarea *t = &g->tareas[g->cantidad];
  strncpy(t->titulo, titulo, MAX_TITULO - 1);
  t->titulo[MAX_TITULO - 1] = '\0';
  t->prioridad = prioridad;
  t->estado = PENDIENTE;
  g->cantidad++;
  return 0;
}

// BUG 1: no verifica que idx esté en rango → segfault
void gestor_completar(GestorTareas *g, int idx) {
  g->tareas[idx].estado = COMPLETADA;
}

// BUG 2: cuenta mal las tareas completadas
int gestor_contar_completadas(GestorTareas *g) {
  int count = 0;
  for (int i = 1; i < g->cantidad; i++) {  // Empieza en 1, debería ser 0
    if (g->tareas[i].estado == COMPLETADA) {
      count++;
    }
  }
  return count;
}

void gestor_imprimir(GestorTareas *g) {
  for (int i = 0; i < g->cantidad; i++) {
    Tarea *t = &g->tareas[i];
    printf("  [%d] P%d %-30s %s\n", i, t->prioridad, t->titulo,
           estado_str(t->estado));
  }
}

// BUG 3: no libera g->tareas → memory leak
void gestor_destruir(GestorTareas *g) {
  // Falta: free(g->tareas);
  free(g);
}

// BUG 4: bucle infinito (no llamada desde main por defecto)
void gestor_buscar_prioridad(GestorTareas *g, int prioridad) {
  int i = 0;
  while (i < g->cantidad) {
    if (g->tareas[i].prioridad == prioridad) {
      printf("  Encontrada: %s\n", g->tareas[i].titulo);
      // BUG 4: falta i++ aquí, se queda en el mismo elemento
    }
    // i++ debería estar fuera del if, o dentro del if falta el else con i++
    // En realidad, falta un i++ incondicional
  }
}

int main() {
  printf("=== Sesion completa ===\n\n");

  GestorTareas *gestor = gestor_crear(MAX_TAREAS);
  if (gestor == NULL) {
    fprintf(stderr, "Error al crear gestor\n");
    return 1;
  }

  // Agregar tareas
  gestor_agregar(gestor, "Configurar WebGPU", 1);
  gestor_agregar(gestor, "Crear vertex buffer", 1);
  gestor_agregar(gestor, "Cargar shader WGSL", 2);
  gestor_agregar(gestor, "Implementar render loop", 2);
  gestor_agregar(gestor, "Agregar textura", 3);

  printf("--- Tareas ---\n");
  gestor_imprimir(gestor);

  // Completar algunas
  printf("\nCompletando tareas 0 y 2...\n");
  gestor_completar(gestor, 0);
  gestor_completar(gestor, 2);

  // BUG 1: índice fuera de rango
  printf("Completando tarea 99...\n");
  gestor_completar(gestor, 99);  // SEGFAULT (o corrupción)

  printf("\n--- Estado actualizado ---\n");
  gestor_imprimir(gestor);

  // BUG 2: cuenta mal
  int completadas = gestor_contar_completadas(gestor);
  printf("\nCompletadas: %d (esperado: 2) %s\n",
         completadas, completadas == 2 ? "OK" : "*** ERROR ***");

  // Descomentar para probar BUG 4 (bucle infinito):
  // printf("\nBuscando prioridad 1:\n");
  // gestor_buscar_prioridad(gestor, 1);

  // BUG 3: memory leak
  gestor_destruir(gestor);

  printf("\n=== Fin ===\n");
  return 0;
}

// TODO: Correcciones:
// Bug 1: ___
// Bug 2: ___
// Bug 3: ___
// Bug 4: ___
