# Funciones de `<string.h>`

## La librería estándar de strings

C no tiene operadores para strings (no puedes hacer `s1 + s2` ni `s1 == s2`). En su lugar, usas funciones de `<string.h>`. Todas trabajan con el mismo principio: recorren el array de `char` hasta encontrar `\0`.

## `strlen` — Longitud del string

```c
#include <string.h>

char s[] = "Hola";
size_t len = strlen(s);  // 4 (NO cuenta el \0)
```

- Recorre el string hasta encontrar `\0` y cuenta los caracteres.
- Devuelve `size_t` (entero sin signo).
- **No confundir** con `sizeof(s)` que devuelve 5 (incluye el `\0`).

## `strcmp` — Comparar strings

```c
int resultado = strcmp(s1, s2);
// resultado < 0: s1 va antes que s2 (orden lexicográfico)
// resultado == 0: s1 y s2 son iguales
// resultado > 0: s1 va después que s2
```

- **Nunca uses `==`** para comparar strings. `==` compara direcciones de memoria, no contenido.
- `strncmp(s1, s2, n)` compara solo los primeros `n` caracteres.

```c
if (strcmp(nombre, "admin") == 0) {
    printf("Bienvenido, administrador\n");
}
```

## `strcpy` — Copiar strings

```c
char destino[20];
strcpy(destino, "Hola mundo");
// destino ahora contiene "Hola mundo\0"
```

- **Peligroso**: no verifica que el destino sea suficientemente grande. Si el origen es más largo que el destino → **buffer overflow**.
- Alternativa segura: `strncpy(destino, origen, n)` que copia máximo `n` caracteres.

```c
char destino[5];
strncpy(destino, "Hola mundo", sizeof(destino) - 1);
destino[sizeof(destino) - 1] = '\0';  // strncpy NO garantiza \0 al final
```

## `strcat` — Concatenar strings

```c
char saludo[20] = "Hola ";
strcat(saludo, "mundo");
// saludo ahora es "Hola mundo"
```

- Busca el `\0` del destino y empieza a copiar ahí.
- **Peligroso**: si no hay espacio suficiente → buffer overflow.
- Alternativa: `strncat(dest, src, n)`.

## `snprintf` — La función más segura ⭐

```c
char buffer[50];
int edad = 25;
snprintf(buffer, sizeof(buffer), "Tengo %d anos", edad);
// buffer = "Tengo 25 anos"
```

- **Siempre** respeta el tamaño del buffer (el segundo argumento).
- **Siempre** pone `\0` al final.
- Devuelve cuántos caracteres habría escrito (sin contar `\0`). Si el resultado >= tamaño del buffer, el string fue truncado.
- Es la función **recomendada** para construir strings en C moderno.

```c
// Concatenar de forma segura con snprintf:
char resultado[50];
const char *nombre = "Ana";
const char *apellido = "García";
snprintf(resultado, sizeof(resultado), "%s %s", nombre, apellido);
// resultado = "Ana García"
```

## `strchr` y `strstr` — Buscar

```c
char *pos = strchr("Hola mundo", 'm');   // Busca el char 'm'
// pos apunta a "mundo" (la primera aparición de 'm')

char *sub = strstr("Hola mundo", "mun"); // Busca el substring "mun"
// sub apunta a "mundo"
```

Ambas devuelven `NULL` si no encuentran lo buscado.

## Resumen de seguridad

| Función | Segura | Alternativa segura |
|---------|--------|-------------------|
| `strcpy` | ❌ No verifica tamaño | `strncpy` + `\0` manual |
| `strcat` | ❌ No verifica tamaño | `strncat` |
| `sprintf` | ❌ No verifica tamaño | `snprintf` ⭐ |
| `gets` | ❌❌ Nunca usar | `fgets` ⭐ |
| `strlen` | ✅ Solo lectura | — |
| `strcmp` | ✅ Solo lectura | `strncmp` para parcial |
