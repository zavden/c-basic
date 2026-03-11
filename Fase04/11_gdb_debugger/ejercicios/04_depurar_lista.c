// RETO 04: Depurar una lista enlazada
//
// Este programa implementa una lista enlazada simple con BUGS.
// Tu tarea:
// 1. Compilar con -g -O0
// 2. Ejecutar en GDB
// 3. Encontrar y corregir los bugs (hay 3)
// 4. Verificar que los tests pasan después de corregir
//
// PISTAS:
// - Usa print para seguir los punteros: print *cabeza, print *cabeza->sig
// - Navega la lista en GDB: print nodo->dato, print nodo->sig
// - Un nodo con sig=0x0 es el último de la lista

#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
  int dato;
  struct Nodo *sig;
} Nodo;

// Crear un nuevo nodo
Nodo *nodo_crear(int dato) {
  Nodo *n = malloc(sizeof(Nodo));
  if (n == NULL) return NULL;
  n->dato = dato;
  // BUG 1: falta inicializar n->sig a NULL
  return n;
}

// Insertar al inicio
Nodo *lista_insertar_inicio(Nodo *cabeza, int dato) {
  Nodo *nuevo = nodo_crear(dato);
  if (nuevo == NULL) return cabeza;
  nuevo->sig = cabeza;
  return nuevo;
}

// Contar elementos
int lista_contar(Nodo *cabeza) {
  int count = 0;
  Nodo *actual = cabeza;
  while (actual != NULL) {
    count++;
    actual = actual->sig;
  }
  return count;
}

// Buscar un valor
int lista_buscar(Nodo *cabeza, int valor) {
  Nodo *actual = cabeza;
  while (actual != NULL) {
    if (actual->dato == valor) return 1;
    actual = actual->sig;
  }
  return 0;
}

// Imprimir la lista
void lista_imprimir(Nodo *cabeza) {
  Nodo *actual = cabeza;
  printf("  [");
  while (actual != NULL) {
    printf("%d", actual->dato);
    if (actual->sig != NULL) printf(" -> ");
    actual = actual->sig;
  }
  printf("]\n");
}

// Eliminar un valor (la primera ocurrencia)
Nodo *lista_eliminar(Nodo *cabeza, int valor) {
  if (cabeza == NULL) return NULL;

  // Si es el primer nodo
  if (cabeza->dato == valor) {
    Nodo *siguiente = cabeza->sig;
    free(cabeza);
    return siguiente;
  }

  // Buscar en el resto
  Nodo *actual = cabeza;
  while (actual->sig != NULL) {
    if (actual->sig->dato == valor) {
      Nodo *eliminar = actual->sig;
      actual->sig = eliminar->sig;
      // BUG 2: falta free(eliminar) → memory leak
      return cabeza;
    }
    actual = actual->sig;
  }
  return cabeza;
}

// Liberar toda la lista
void lista_liberar(Nodo *cabeza) {
  Nodo *actual = cabeza;
  while (actual != NULL) {
    Nodo *siguiente = actual->sig;
    free(actual);
    actual = actual;  // BUG 3: debería ser actual = siguiente
  }
}

int main() {
  printf("=== Depurar lista enlazada ===\n\n");

  Nodo *lista = NULL;

  // Insertar elementos
  lista = lista_insertar_inicio(lista, 10);
  lista = lista_insertar_inicio(lista, 20);
  lista = lista_insertar_inicio(lista, 30);
  lista = lista_insertar_inicio(lista, 40);

  printf("Lista: ");
  lista_imprimir(lista);

  // Contar
  int n = lista_contar(lista);
  printf("Elementos: %d (esperado: 4) %s\n",
         n, n == 4 ? "OK" : "*** ERROR ***");

  // Buscar
  int tiene_20 = lista_buscar(lista, 20);
  printf("Buscar 20: %s (esperado: si) %s\n",
         tiene_20 ? "si" : "no", tiene_20 ? "OK" : "*** ERROR ***");

  int tiene_99 = lista_buscar(lista, 99);
  printf("Buscar 99: %s (esperado: no) %s\n",
         tiene_99 ? "si" : "no", !tiene_99 ? "OK" : "*** ERROR ***");

  // Eliminar
  printf("\nEliminar 20:\n");
  lista = lista_eliminar(lista, 20);
  printf("Lista: ");
  lista_imprimir(lista);
  n = lista_contar(lista);
  printf("Elementos: %d (esperado: 3) %s\n",
         n, n == 3 ? "OK" : "*** ERROR ***");

  // Liberar (BUG 3 causa bucle infinito aquí)
  lista_liberar(lista);
  printf("\nLista liberada.\n");

  return 0;
}

// TODO: Después de depurar, escribe las correcciones:
// Bug 1: ___
// Bug 2: ___
// Bug 3: ___
