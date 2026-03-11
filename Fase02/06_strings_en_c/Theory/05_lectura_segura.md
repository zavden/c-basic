# Lectura Segura de Strings: `fgets` y Patrones Defensivos

## El problema con `scanf("%s")`

```c
char buffer[10];
scanf("%s", buffer);
// Si el usuario escribe "HolaMundoCruel" (14 chars) → buffer overflow
```

`scanf("%s")` lee hasta encontrar un espacio o newline, **sin límite de longitud**. Si la entrada es más larga que el buffer → desbordamiento.

## `fgets`: la forma correcta

```c
char buffer[50];
fgets(buffer, sizeof(buffer), stdin);
```

- **Primer argumento**: el buffer donde guardar el texto.
- **Segundo argumento**: tamaño máximo (lee como máximo `n-1` caracteres y pone `\0`).
- **Tercer argumento**: de dónde leer (`stdin` = teclado).

`fgets` **siempre** respeta el límite. Si la entrada es más larga, simplemente la trunca.

## El newline molesto

`fgets` incluye el `\n` (Enter) al final del string si cabe:

```c
char nombre[20];
printf("Tu nombre: ");
fgets(nombre, sizeof(nombre), stdin);
// Si escribes "Ana" + Enter → nombre = "Ana\n\0"
```

Para eliminarlo:

```c
// Patrón para quitar el \n de fgets
char *pos = strchr(nombre, '\n');
if (pos != NULL) {
    *pos = '\0';  // Reemplaza \n por \0
}
```

O la versión compacta:

```c
nombre[strcspn(nombre, "\n")] = '\0';
```

`strcspn(s, "\n")` devuelve la posición del primer `\n` (o la longitud si no hay `\n`). Es idiomático y seguro.

## `scanf` con límite (alternativa parcial)

```c
char buffer[10];
scanf("%9s", buffer);  // Lee máximo 9 chars (9 = tamaño - 1)
```

El número en `%9s` limita la lectura. Pero `scanf("%s")` sigue sin leer espacios. Para leer una línea completa con espacios, usa `fgets`.

## Patrón completo de lectura segura

```c
#include <stdio.h>
#include <string.h>

void leer_linea(char *buffer, int tamano) {
    printf("> ");
    if (fgets(buffer, tamano, stdin) != NULL) {
        // Quitar el \n si existe
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int main() {
    char nombre[50];
    leer_linea(nombre, sizeof(nombre));
    printf("Hola, %s!\n", nombre);
    return 0;
}
```

## Leer números de forma segura

Para leer un número, usa `fgets` + `atoi`/`strtol` en vez de `scanf("%d")`:

```c
char linea[20];
fgets(linea, sizeof(linea), stdin);
int numero = atoi(linea);      // Conversión simple (sin validación)

// O mejor: strtol con validación
char *fin;
long valor = strtol(linea, &fin, 10);
if (fin == linea) {
    printf("No es un numero valido\n");
}
```

## Resumen de patrones

| Tarea | Forma peligrosa | Forma segura |
|-------|----------------|--------------|
| Leer texto | `scanf("%s", buf)` | `fgets(buf, sizeof(buf), stdin)` |
| Leer línea | `gets(buf)` ❌ | `fgets(buf, sizeof(buf), stdin)` |
| Leer número | `scanf("%d", &n)` (no valida) | `fgets` + `strtol` |
| Quitar `\n` | — | `buf[strcspn(buf, "\n")] = '\0'` |
