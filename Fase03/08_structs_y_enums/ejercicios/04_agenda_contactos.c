// RETO 04: Agenda de Contactos Dinámica
// Enunciado: Crea una agenda que almacene contactos en un array dinámico
// (malloc/realloc) y permita agregar, buscar e imprimir contactos.
//
// REQUISITOS:
// - typedef struct Contacto con: nombre (char[40]), telefono (char[20]), email (char[50]).
// - typedef struct Agenda con: contactos (Contacto*), tamano (int), capacidad (int).
// - Función agenda_init(Agenda *a, int capacidad) que reserve memoria.
// - Función agenda_agregar(Agenda *a, nombre, telefono, email) que añada un contacto.
//   Si el array está lleno, duplicar capacidad con realloc.
// - Función agenda_buscar(const Agenda *a, const char *nombre) que busque por nombre
//   (con strstr para búsqueda parcial) y retorne el índice o -1.
// - Función agenda_imprimir(const Agenda *a) que muestre todos los contactos.
// - Función agenda_free(Agenda *a) que libere la memoria.
// - En main: crear agenda, agregar al menos 5 contactos, buscar uno, imprimir todos.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// BONUS: Función agenda_eliminar(Agenda *a, int indice) que elimine un contacto
// moviendo los posteriores una posición hacia atrás.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO: Define los structs

// TODO: Implementa las funciones

int main() {
  // TODO: Crear agenda, agregar contactos, buscar, imprimir, liberar
  return 0;
}
