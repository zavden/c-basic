#include <stdio.h>

int main() {
  // C NO verifica los límites de un array.
  // Acceder fuera de los límites es COMPORTAMIENTO INDEFINIDO:
  // puede funcionar, corromper datos o crashear.

  int arr[5] = {10, 20, 30, 40, 50};
  int secreto = 12345;

  printf("=== Array de 5 elementos ===\n");
  for (int i = 0; i < 5; i++) {
    printf("  arr[%d] = %d  (direccion: %p)\n", i, arr[i], (void *)&arr[i]);
  }
  printf("\nsecret = %d (direccion: %p)\n", secreto, (void *)&secreto);

  // Leer fuera de límites: NO da error, lee lo que haya en esa posición
  printf("\n=== Leer fuera de limites (peligroso) ===\n");
  printf("  arr[5]  = %d  (fuera del array: lee basura o variable vecina)\n",
         arr[5]);
  printf("  arr[-1] = %d  (antes del array: mas basura)\n", arr[-1]);

  // Esto es un BUFFER OVERFLOW cuando es escritura:
  // arr[5] = 99;  // Podría sobrescribir 'secreto' u otra variable
  // Es la base del exploit más clásico en seguridad informática.

  // Cómo protegerte:
  printf("\n=== Proteccion: verificar limites manualmente ===\n");

  int indice = 7;  // Simulamos un índice que viene del usuario
  int n = sizeof(arr) / sizeof(arr[0]);

  if (indice >= 0 && indice < n) {
    printf("  arr[%d] = %d\n", indice, arr[indice]);
  } else {
    printf("  Indice %d fuera de rango [0, %d)\n", indice, n);
  }

  // Función segura de acceso
  printf("\n=== Patron seguro ===\n");
  for (int i = -1; i <= 6; i++) {
    if (i >= 0 && i < n) {
      printf("  arr[%d] = %d (valido)\n", i, arr[i]);
    } else {
      printf("  arr[%d] = ??? (fuera de limites, no accedemos)\n", i);
    }
  }

  printf("\n=== Resumen ===\n");
  printf("C confia en que TU verificas los limites.\n");
  printf("Si no lo haces:\n");
  printf("  - Lectura fuera: obtienes basura (datos de otras variables).\n");
  printf("  - Escritura fuera: corrompes datos de otras variables.\n");
  printf("  - Escritura muy fuera: Segmentation fault (crash).\n");
  printf("  - Peor caso: vulnerabilidad de seguridad explotable.\n");

  return 0;
}
