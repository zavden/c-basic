#include <stdio.h>

// La sintaxis de punteros a funciones es compleja.
// typedef la simplifica enormemente.

// Sin typedef: int (*)(int, int) es el tipo de un puntero a función
// Con typedef: creamos un nombre legible para ese tipo

typedef int (*OperacionBinaria)(int, int);
typedef void (*AccionVoid)(void);

// Funciones que cumplen la firma OperacionBinaria
int sumar(int a, int b) { return a + b; }
int restar(int a, int b) { return a - b; }
int multiplicar(int a, int b) { return a * b; }

int dividir(int a, int b) {
  if (b == 0) return 0;
  return a / b;
}

// Funciones que cumplen la firma AccionVoid
void saludar(void) { printf("  Hola!\n"); }
void despedir(void) { printf("  Adios!\n"); }

// Función que RECIBE un callback (mucho más legible con typedef)
void ejecutar_operacion(int a, int b, OperacionBinaria op, const char *nombre) {
  printf("  %s(%d, %d) = %d\n", nombre, a, b, op(a, b));
}

// Función que RETORNA un puntero a función
OperacionBinaria obtener_operacion(char simbolo) {
  switch (simbolo) {
    case '+': return sumar;
    case '-': return restar;
    case '*': return multiplicar;
    case '/': return dividir;
    default:  return NULL;
  }
}

int main() {
  printf("=== typedef simplifica punteros a funciones ===\n\n");

  // Usar el tipo con typedef
  OperacionBinaria op = sumar;
  printf("op = sumar: op(10, 3) = %d\n", op(10, 3));

  op = multiplicar;
  printf("op = multiplicar: op(10, 3) = %d\n\n", op(10, 3));

  // Pasar como callback (muy legible)
  printf("=== Callbacks con typedef ===\n");
  ejecutar_operacion(100, 7, sumar, "sumar");
  ejecutar_operacion(100, 7, restar, "restar");
  ejecutar_operacion(100, 7, multiplicar, "multiplicar");
  ejecutar_operacion(100, 7, dividir, "dividir");

  // Array de punteros a funciones con typedef
  printf("\n=== Dispatch table con typedef ===\n");
  OperacionBinaria ops[] = {sumar, restar, multiplicar, dividir};
  const char *nombres[] = {"+", "-", "*", "/"};

  for (int i = 0; i < 4; i++) {
    printf("  50 %s 8 = %d\n", nombres[i], ops[i](50, 8));
  }

  // Función que retorna un puntero a función
  printf("\n=== Funcion que retorna puntero a funcion ===\n");
  char simbolos[] = {'+', '-', '*', '/', '?'};
  for (int i = 0; i < 5; i++) {
    OperacionBinaria fn = obtener_operacion(simbolos[i]);
    if (fn != NULL) {
      printf("  '%c': 20 op 4 = %d\n", simbolos[i], fn(20, 4));
    } else {
      printf("  '%c': operacion no reconocida\n", simbolos[i]);
    }
  }

  // AccionVoid: array de acciones
  printf("\n=== Array de acciones void ===\n");
  AccionVoid acciones[] = {saludar, despedir};
  for (int i = 0; i < 2; i++) {
    acciones[i]();
  }

  // Sin typedef, la declaración de 'ops' sería:
  // int (*ops[])(int, int) = {sumar, restar, multiplicar, dividir};
  // Con typedef: OperacionBinaria ops[] = {...};
  // Mucho más legible.

  return 0;
}
