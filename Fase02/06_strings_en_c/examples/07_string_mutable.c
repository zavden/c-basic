#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
  // Un string declarado como char[] es MUTABLE: puedes cambiar sus caracteres.
  // Esto es diferente de Python, donde los strings son inmutables.

  char palabra[] = "hola mundo";

  printf("=== Modificar caracteres individuales ===\n");
  printf("Antes: \"%s\"\n", palabra);

  palabra[0] = 'H';   // Cambiar 'h' por 'H'
  palabra[5] = 'M';   // Cambiar 'm' por 'M'
  printf("Despues: \"%s\"\n", palabra);

  // Convertir a mayúsculas carácter por carácter
  printf("\n=== Convertir a mayusculas ===\n");
  char texto[] = "programar en c es divertido";
  printf("Antes: \"%s\"\n", texto);

  for (int i = 0; texto[i] != '\0'; i++) {
    texto[i] = toupper(texto[i]);  // toupper de <ctype.h>
  }
  printf("Despues: \"%s\"\n", texto);

  // Convertir a minúsculas
  for (int i = 0; texto[i] != '\0'; i++) {
    texto[i] = tolower(texto[i]);
  }
  printf("Minusculas: \"%s\"\n", texto);

  // Reemplazar un carácter específico
  printf("\n=== Reemplazar caracteres ===\n");
  char ruta[] = "/home/user/documents/file.txt";
  printf("Antes: \"%s\"\n", ruta);

  for (int i = 0; ruta[i] != '\0'; i++) {
    if (ruta[i] == '/') {
      ruta[i] = '\\';  // Cambiar / por \ (estilo Windows)
    }
  }
  printf("Despues: \"%s\"\n", ruta);

  // Censurar vocales
  printf("\n=== Censurar vocales ===\n");
  char mensaje[] = "Este es un mensaje secreto";
  printf("Original: \"%s\"\n", mensaje);

  for (int i = 0; mensaje[i] != '\0'; i++) {
    char c = tolower(mensaje[i]);
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
      mensaje[i] = '*';
    }
  }
  printf("Censurado: \"%s\"\n", mensaje);

  // Recorrer con puntero (estilo C idiomático)
  printf("\n=== Recorrer con puntero ===\n");
  char frase[] = "punteros";
  printf("Original: \"%s\" -> ", frase);
  for (char *p = frase; *p != '\0'; p++) {
    *p = toupper(*p);
  }
  printf("Mayusculas: \"%s\"\n", frase);

  return 0;
}
