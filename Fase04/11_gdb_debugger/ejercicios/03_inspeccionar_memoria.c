// RETO 03: Inspeccionar structs, arrays y punteros con GDB
//
// Este programa funciona correctamente. Tu tarea es EXPLORARLO con GDB:
// 1. Compilar con -g -O0
// 2. Poner breakpoints y usar print para inspeccionar cada estructura
// 3. Completar las preguntas al final del archivo
//
// Comandos a practicar:
//   print *ptr@N         ← ver N elementos desde ptr
//   print struct.campo   ← acceder a campos
//   ptype variable       ← ver el tipo
//   x/Nxw &variable      ← examinar N words en hexadecimal
//   info locals           ← todas las variables locales

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  float x, y;
} Punto;

typedef struct {
  char nombre[20];
  Punto vertices[3];
  float area;
} Triangulo;

float calcular_area(Punto a, Punto b, Punto c) {
  // Fórmula del shoelace
  return 0.5f * ((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y));
  // Puede ser negativa (orientación), tomamos valor absoluto
}

float abs_float(float x) {
  return x < 0 ? -x : x;
}

int main() {
  printf("=== Inspeccionar memoria ===\n\n");

  // Un solo punto
  Punto p = {3.0f, 4.0f};
  printf("Punto: (%.1f, %.1f)\n", p.x, p.y);
  // GDB: print p → {x = 3, y = 4}

  // Array de puntos
  Punto vertices[] = {
    {0.0f, 0.0f},
    {4.0f, 0.0f},
    {2.0f, 3.0f},
  };
  int n = 3;
  printf("Vertices: ");
  for (int i = 0; i < n; i++) {
    printf("(%.1f,%.1f) ", vertices[i].x, vertices[i].y);
  }
  printf("\n");
  // GDB: print *vertices@3

  // Struct con array anidado
  Triangulo tri = {
    .nombre = "Triangulo A",
    .vertices = {{0, 0}, {4, 0}, {2, 3}},
  };
  tri.area = abs_float(calcular_area(tri.vertices[0], tri.vertices[1], tri.vertices[2]));
  printf("Triangulo: %s, area = %.2f\n", tri.nombre, tri.area);
  // GDB: print tri → todo el struct
  // GDB: print tri.vertices[1] → {x = 4, y = 0}

  // Memoria dinámica
  int cantidad = 5;
  Punto *nube = malloc((size_t)cantidad * sizeof(Punto));
  for (int i = 0; i < cantidad; i++) {
    nube[i] = (Punto){(float)i, (float)(i * i)};
  }
  printf("\nNube de puntos:\n");
  for (int i = 0; i < cantidad; i++) {
    printf("  nube[%d] = (%.1f, %.1f)\n", i, nube[i].x, nube[i].y);
  }
  // GDB: print *nube@5 → los 5 puntos dinámicos

  // Puntero a struct
  Triangulo *ptr_tri = &tri;
  printf("\nVia puntero: %s\n", ptr_tri->nombre);
  // GDB: print *ptr_tri → todo el struct
  // GDB: print ptr_tri->vertices[2].y → coordenada y del tercer vértice

  free(nube);
  return 0;
}

// TODO: Responde usando GDB (sin mirar el código, solo con print):
//
// 1. ¿Cuál es el valor de tri.vertices[2]?
//    Respuesta: ___
//
// 2. ¿Cuántos bytes ocupa un Punto? (print sizeof(Punto))
//    Respuesta: ___
//
// 3. ¿Cuántos bytes ocupa un Triangulo? (print sizeof(Triangulo))
//    Respuesta: ___
//
// 4. ¿Cuál es la dirección del primer vértice de tri? (print &tri.vertices[0])
//    Respuesta: ___
//
// 5. ¿Cuál es nube[3]? (print nube[3])
//    Respuesta: ___
