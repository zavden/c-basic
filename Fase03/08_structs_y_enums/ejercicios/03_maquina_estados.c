// RETO 03: Máquina de Estados de un Semáforo
// Enunciado: Implementa un semáforo con 3 estados (ROJO, AMARILLO, VERDE)
// que cambia automáticamente cada N segundos simulados.
//
// REQUISITOS:
// - typedef enum EstadoSemaforo con: ROJO, AMARILLO, VERDE.
// - typedef struct Semaforo con: estado (EstadoSemaforo), segundos_en_estado (int),
//   duracion_rojo (int), duracion_amarillo (int), duracion_verde (int).
// - Función semaforo_init que configure las duraciones (ej: rojo=5, amarillo=2, verde=4).
// - Función semaforo_tick(Semaforo *s) que avance 1 segundo y cambie de estado
//   cuando se cumple la duración (VERDE -> AMARILLO -> ROJO -> VERDE ...).
// - Función semaforo_nombre(EstadoSemaforo e) que retorne el nombre como string.
// - En main: simular 20 ticks e imprimir el estado en cada uno.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// BONUS: Implementa un cruce con 2 semáforos sincronizados (cuando uno está
// verde, el otro está rojo).
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

// TODO: Define el enum y struct

// TODO: Implementa semaforo_init

// TODO: Implementa semaforo_tick

// TODO: Implementa semaforo_nombre

int main() {
  // TODO: Simular 20 ticks
  return 0;
}
