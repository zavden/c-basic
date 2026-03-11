#include <stdio.h>
#include <string.h>

int main() {
  // strchr: busca un CARÁCTER en un string
  // strstr: busca un SUBSTRING en un string
  // Ambas devuelven un puntero a la primera aparición, o NULL si no existe.

  char texto[] = "Aprender C es fundamental para WebGPU";

  // strchr: buscar un carácter
  printf("=== strchr: buscar caracter ===\n");
  printf("Texto: \"%s\"\n\n", texto);

  char *pos = strchr(texto, 'C');
  if (pos != NULL) {
    printf("'C' encontrada en posicion %td: \"%s\"\n", pos - texto, pos);
  }

  pos = strchr(texto, 'z');
  if (pos == NULL) {
    printf("'z' no encontrada.\n");
  }

  // Buscar todas las ocurrencias de un carácter
  printf("\n=== Todas las ocurrencias de 'e' ===\n");
  char *buscar = texto;
  int cuenta = 0;
  while ((buscar = strchr(buscar, 'e')) != NULL) {
    printf("  Posicion %td: '%c'\n", buscar - texto, *buscar);
    buscar++;  // Avanzar para no encontrar el mismo de nuevo
    cuenta++;
  }
  printf("Total: %d ocurrencias de 'e'\n", cuenta);

  // strstr: buscar un substring
  printf("\n=== strstr: buscar substring ===\n");
  char *sub = strstr(texto, "fundamental");
  if (sub != NULL) {
    printf("\"fundamental\" encontrado en posicion %td\n", sub - texto);
    printf("Desde ahi: \"%s\"\n", sub);
  }

  sub = strstr(texto, "Python");
  if (sub == NULL) {
    printf("\"Python\" no encontrado.\n");
  }

  // strrchr: buscar la ÚLTIMA ocurrencia de un carácter
  printf("\n=== strrchr: ultima ocurrencia ===\n");
  char ruta[] = "/home/user/docs/file.txt";
  char *ultima_barra = strrchr(ruta, '/');
  if (ultima_barra != NULL) {
    printf("Ruta: \"%s\"\n", ruta);
    printf("Nombre del archivo: \"%s\"\n", ultima_barra + 1);
  }

  // Extraer extensión de un archivo
  char *punto = strrchr(ruta, '.');
  if (punto != NULL) {
    printf("Extension: \"%s\"\n", punto);  // ".txt"
  }

  // strcspn y strspn: buscar conjuntos de caracteres
  printf("\n=== strcspn: posicion del primer match de un conjunto ===\n");
  char entrada[] = "usuario123@email.com";
  size_t pos_arroba = strcspn(entrada, "@");
  printf("\"%s\"\n", entrada);
  printf("'@' esta en posicion %zu\n", pos_arroba);

  // Extraer la parte antes del @
  char usuario[50];
  strncpy(usuario, entrada, pos_arroba);
  usuario[pos_arroba] = '\0';
  printf("Usuario: \"%s\"\n", usuario);

  return 0;
}
