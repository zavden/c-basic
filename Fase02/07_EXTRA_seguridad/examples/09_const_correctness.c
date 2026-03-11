#include <stdio.h>
#include <string.h>

// const correctness: usar 'const' para documentar y PROTEGER datos
// que no deben modificarse. El compilador te avisa si lo violas.

// Esta función PROMETE no modificar el array (solo lectura)
int buscar(const int *arr, int n, int valor) {
  for (int i = 0; i < n; i++) {
    if (arr[i] == valor) return i;
    // arr[i] = 0;  // ERROR DE COMPILACIÓN: arr es const
  }
  return -1;
}

// Esta función NECESITA modificar el array
void llenar(int *arr, int n, int valor) {
  for (int i = 0; i < n; i++) {
    arr[i] = valor;
  }
}

// Imprimir: solo lectura → const
void imprimir(const int *arr, int n) {
  printf("  [");
  for (int i = 0; i < n; i++) {
    printf("%d", arr[i]);
    if (i < n - 1) printf(", ");
  }
  printf("]\n");
}

// String que solo se lee: const char*
void saludar(const char *nombre) {
  printf("  Hola, %s!\n", nombre);
  // nombre[0] = 'X';  // ERROR DE COMPILACIÓN
}

// String que se modifica: char* (sin const)
void a_mayusculas(char *s) {
  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] >= 'a' && s[i] <= 'z') {
      s[i] -= 32;
    }
  }
}

int main() {
  printf("=== const correctness ===\n\n");

  int datos[] = {10, 20, 30, 40, 50};
  int n = 5;

  // Funciones const: no modifican
  printf("--- Funciones de solo lectura (const) ---\n");
  printf("buscar(datos, 5, 30) = %d\n", buscar(datos, n, 30));
  printf("Array: ");
  imprimir(datos, n);

  // Funciones sin const: modifican
  printf("\n--- Funciones que modifican (sin const) ---\n");
  llenar(datos, n, 99);
  printf("Despues de llenar(99): ");
  imprimir(datos, n);

  // const con strings
  printf("\n--- const con strings ---\n");
  const char *literal = "Inmutable";
  saludar(literal);
  // a_mayusculas(literal);  // WARNING: descarta 'const'

  char mutable[] = "mutable";
  a_mayusculas(mutable);
  printf("  Despues de a_mayusculas: \"%s\"\n", mutable);

  // Los 4 niveles de const con punteros
  printf("\n--- 4 niveles de const ---\n");

  int x = 10;

  int *p1 = &x;              // Puntero mutable a dato mutable
  const int *p2 = &x;        // Puntero mutable a dato CONST (no puedes *p2 = ...)
  int *const p3 = &x;        // Puntero CONST a dato mutable (no puedes p3 = ...)
  const int *const p4 = &x;  // Puntero CONST a dato CONST (nada se puede cambiar)

  *p1 = 20;    // OK
  // *p2 = 20; // ERROR: dato es const
  *p3 = 30;    // OK: dato es mutable
  // p3 = &x;  // ERROR: puntero es const
  // *p4 = 40; // ERROR: dato es const
  // p4 = &x;  // ERROR: puntero es const

  printf("  int *p           -> todo mutable\n");
  printf("  const int *p     -> dato protegido (lo mas comun)\n");
  printf("  int *const p     -> puntero fijo, dato mutable\n");
  printf("  const int *const -> todo protegido\n");

  // Suprimir warnings de variables no usadas
  (void)p2;
  (void)p4;

  printf("\n=== Regla ===\n");
  printf("Si una funcion NO modifica el dato, usa const.\n");
  printf("El compilador te protege de errores accidentales.\n");

  return 0;
}
