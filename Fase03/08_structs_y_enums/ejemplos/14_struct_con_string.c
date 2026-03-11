#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dos formas de almacenar strings en structs, con trade-offs distintos.

// Opción A: char array fijo dentro del struct
typedef struct {
  char nombre[50];    // 50 bytes SIEMPRE, incluso si el nombre tiene 3 chars
  char email[100];    // 100 bytes SIEMPRE
  int edad;
} ContactoFijo;

// Opción B: puntero a string (almacenado aparte)
typedef struct {
  char *nombre;       // 8 bytes (solo el puntero), string en otro malloc
  char *email;        // 8 bytes (solo el puntero)
  int edad;
} ContactoFlexible;

ContactoFlexible *contacto_crear(const char *nombre, const char *email,
                                  int edad) {
  ContactoFlexible *c = malloc(sizeof(ContactoFlexible));
  if (c == NULL) return NULL;

  c->nombre = malloc(strlen(nombre) + 1);
  c->email = malloc(strlen(email) + 1);
  if (c->nombre == NULL || c->email == NULL) {
    free(c->nombre);
    free(c->email);
    free(c);
    return NULL;
  }
  strcpy(c->nombre, nombre);
  strcpy(c->email, email);
  c->edad = edad;
  return c;
}

void contacto_destruir(ContactoFlexible *c) {
  if (c == NULL) return;
  free(c->nombre);
  free(c->email);
  free(c);
}

int main() {
  printf("=== Strings en structs: char[] vs char* ===\n\n");

  // Opción A: char array fijo
  printf("--- Opcion A: char array fijo ---\n");
  ContactoFijo fijo = {
    .nombre = "Ana",      // Solo usa 4 bytes de los 50
    .email = "ana@x.com", // Solo usa 10 bytes de los 100
    .edad = 25,
  };
  printf("  %s, %s, %d\n", fijo.nombre, fijo.email, fijo.edad);
  printf("  sizeof = %zu bytes (siempre fijo)\n\n", sizeof(ContactoFijo));

  // Copia: funciona directamente con =
  ContactoFijo copia = fijo;
  copia.edad = 99;
  printf("  Copia con =: %s, edad=%d (original: %d)\n",
         copia.nombre, copia.edad, fijo.edad);
  printf("  La copia es independiente (el string esta DENTRO del struct)\n\n");

  // Opción B: char* (puntero)
  printf("--- Opcion B: char* puntero ---\n");
  ContactoFlexible *flex = contacto_crear("Ana", "ana@x.com", 25);
  if (flex == NULL) return 1;
  printf("  %s, %s, %d\n", flex->nombre, flex->email, flex->edad);
  printf("  sizeof struct = %zu bytes (solo punteros + edad)\n",
         sizeof(ContactoFlexible));
  printf("  Memoria real: %zu + %zu + %zu = %zu bytes\n",
         sizeof(ContactoFlexible),
         strlen(flex->nombre) + 1,
         strlen(flex->email) + 1,
         sizeof(ContactoFlexible) + strlen(flex->nombre) + 1 +
         strlen(flex->email) + 1);

  // Peligro: copiar con = solo copia el puntero, no el string
  printf("\n--- Peligro de shallow copy ---\n");
  ContactoFlexible copia_mala = *flex;
  printf("  copia_mala.nombre = %p (MISMA direccion que flex->nombre)\n",
         (void *)copia_mala.nombre);
  printf("  Si haces free(flex), copia_mala.nombre es dangling!\n");
  printf("  Para copiar bien: malloc nuevo + strcpy (deep copy)\n\n");

  // Comparación
  printf("=== Comparacion ===\n");
  printf("  %-20s %-25s %-25s\n", "Aspecto", "char nombre[50]", "char *nombre");
  printf("  %-20s %-25s %-25s\n", "-------", "---------------", "------------");
  printf("  %-20s %-25s %-25s\n", "Memoria", "Fija (desperdicio)", "Exacta");
  printf("  %-20s %-25s %-25s\n", "Copia con =", "OK (deep copy)", "PELIGROSO (shallow)");
  printf("  %-20s %-25s %-25s\n", "Free", "No necesario", "Obligatorio");
  printf("  %-20s %-25s %-25s\n", "Max longitud", "49 chars", "Ilimitada");
  printf("  %-20s %-25s %-25s\n", "Complejidad", "Simple", "Mas malloc/free");

  contacto_destruir(flex);

  return 0;
}
