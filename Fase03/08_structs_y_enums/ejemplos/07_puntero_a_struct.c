#include <stdio.h>

typedef struct {
  char nombre[30];
  int edad;
  float salario;
} Empleado;

// Recibe puntero const: solo lectura (no modifica)
void imprimir(const Empleado *e) {
  printf("  %s, %d anos, $%.2f\n", e->nombre, e->edad, e->salario);
}

// Recibe puntero: modifica el original
void aumentar_salario(Empleado *e, float porcentaje) {
  e->salario *= (1.0f + porcentaje / 100.0f);
}

// Recibe puntero: rellena los campos (patrón "init")
void empleado_init(Empleado *e, const char *nombre, int edad, float salario) {
  snprintf(e->nombre, sizeof(e->nombre), "%s", nombre);
  e->edad = edad;
  e->salario = salario;
}

int main() {
  printf("=== Puntero a struct y operador -> ===\n\n");

  Empleado emp = {"Ana Garcia", 30, 45000.0f};

  // Operador . con variable directa
  printf("Con . (variable directa):\n");
  printf("  emp.nombre = %s\n", emp.nombre);
  printf("  emp.salario = %.2f\n\n", emp.salario);

  // Operador -> con puntero
  Empleado *ptr = &emp;
  printf("Con -> (puntero):\n");
  printf("  ptr->nombre = %s\n", ptr->nombre);
  printf("  ptr->salario = %.2f\n\n", ptr->salario);

  // -> es azúcar sintáctico para (*ptr).
  printf("Equivalencia:\n");
  printf("  ptr->edad   = %d\n", ptr->edad);
  printf("  (*ptr).edad = %d\n\n", (*ptr).edad);

  // Pasar a funciones por puntero
  printf("=== Funciones con puntero a struct ===\n");
  printf("Antes del aumento:\n");
  imprimir(&emp);

  aumentar_salario(&emp, 10);
  printf("Despues del 10%% de aumento:\n");
  imprimir(&emp);

  // Patrón init
  printf("\nPatron init:\n");
  Empleado nuevo;
  empleado_init(&nuevo, "Carlos Lopez", 25, 35000.0f);
  imprimir(&nuevo);

  // ¿Por qué puntero y no valor?
  printf("\n=== Por que puntero? ===\n");
  printf("sizeof(Empleado) = %zu bytes\n", sizeof(Empleado));
  printf("sizeof(Empleado*) = %zu bytes\n", sizeof(Empleado *));
  printf("Pasar por puntero: 8 bytes (solo la direccion)\n");
  printf("Pasar por valor: %zu bytes (copia completa)\n", sizeof(Empleado));

  return 0;
}
