// RETO 05: Validador de Contraseñas
// Enunciado: Pide al usuario una contraseña (como una serie de caracteres
// individuales leídos con un bucle) y verifica que cumple estos requisitos:
//
//   1. Longitud mínima de 8 caracteres.
//   2. Contiene al menos una letra mayúscula (A-Z).
//   3. Contiene al menos una letra minúscula (a-z).
//   4. Contiene al menos un dígito (0-9).
//
// PISTAS:
// - Puedes leer la contraseña como un array de char:
//     char password[100];
//     printf("Contrasena: ");
//     scanf("%99s", password);   // %99s lee hasta 99 chars (sin espacios)
//   (Nota: no necesitas & con arrays de char, ya son direcciones)
// - Para recorrer el string, usa un while hasta encontrar '\0':
//     int i = 0;
//     while (password[i] != '\0') { ... i++; }
// - Para verificar caracteres, puedes comparar con rangos ASCII:
//     if (c >= 'A' && c <= 'Z')  -> es mayúscula
//     if (c >= 'a' && c <= 'z')  -> es minúscula
//     if (c >= '0' && c <= '9')  -> es dígito
// - Usa variables int como flags (0 o 1) para cada requisito.
//
// REQUISITOS:
// - Imprime qué requisitos se cumplen y cuáles no.
// - Al final, imprime "VALIDA" o "INVALIDA".
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa el validador aquí
  return 0;
}
