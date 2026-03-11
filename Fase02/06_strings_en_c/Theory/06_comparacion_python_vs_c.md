# Strings: Python vs C — Guía de Traducción

## Operaciones comunes lado a lado

### Longitud

```python
# Python
s = "Hola"
print(len(s))  # 4
```

```c
// C
#include <string.h>
char s[] = "Hola";
printf("%zu\n", strlen(s));  // 4
// OJO: sizeof(s) = 5 (incluye \0)
```

### Comparar

```python
# Python
if s1 == s2:
    print("iguales")
```

```c
// C
#include <string.h>
if (strcmp(s1, s2) == 0) {   // 0 = iguales
    printf("iguales\n");
}
// NUNCA: if (s1 == s2)  ← compara DIRECCIONES, no contenido
```

### Concatenar

```python
# Python
saludo = nombre + " " + apellido
```

```c
// C — Opción 1: strcat (peligroso)
char saludo[100] = "";
strcat(saludo, nombre);
strcat(saludo, " ");
strcat(saludo, apellido);

// C — Opción 2: snprintf (seguro y recomendado)
char saludo[100];
snprintf(saludo, sizeof(saludo), "%s %s", nombre, apellido);
```

### Acceder a un carácter

```python
# Python
c = s[0]   # Acceso (inmutable, no puedes cambiar)
```

```c
// C
char c = s[0];   // Acceso
s[0] = 'M';      // Modificar (solo si s es char[], no char*)
```

### Buscar un carácter o substring

```python
# Python
pos = s.find("mundo")    # -1 si no existe
if "mundo" in s:
    print("encontrado")
```

```c
// C
#include <string.h>
char *pos = strstr(s, "mundo");  // NULL si no existe
if (pos != NULL) {
    printf("encontrado en posicion %td\n", pos - s);
}
```

### Convertir a mayúsculas/minúsculas

```python
# Python
s_upper = s.upper()
s_lower = s.lower()
```

```c
// C — No hay función directa para strings completos
// Debes recorrer carácter a carácter
#include <ctype.h>
for (int i = 0; s[i] != '\0'; i++) {
    s[i] = toupper(s[i]);  // o tolower()
}
```

### Convertir número a string

```python
# Python
s = str(42)
s = f"Edad: {edad}"
```

```c
// C
char s[20];
snprintf(s, sizeof(s), "%d", 42);
snprintf(s, sizeof(s), "Edad: %d", edad);
```

### Convertir string a número

```python
# Python
n = int("42")
f = float("3.14")
```

```c
// C
#include <stdlib.h>
int n = atoi("42");          // Simple, sin validación
double f = atof("3.14");     // Simple, sin validación
long n2 = strtol("42", NULL, 10);  // Con validación de errores
```

## Diferencias fundamentales

| Concepto | Python | C |
|----------|--------|---|
| Tipo | `str` (objeto) | `char[]` (array de bytes) |
| Mutabilidad | Inmutable | Mutable si es `char[]` |
| Memoria | Automática (GC) | Manual (tú decides el tamaño) |
| `\0` terminador | No existe | **Obligatorio** |
| `+` concatena | Sí | No (usa `snprintf`) |
| `==` compara | Contenido | **Direcciones** (usa `strcmp`) |
| f-strings | `f"Hola {n}"` | `snprintf(buf, sz, "Hola %d", n)` |
| Slicing | `s[1:3]` | Manual con punteros |
| `.split()` | Sí (retorna lista) | `strtok()` (modifica el original) |

## La mentalidad C

En Python piensas: "los strings son valores que puedo manipular libremente".
En C piensas: "los strings son **buffers de bytes con un tamaño fijo** que debo gestionar con cuidado, verificando siempre que no me salgo del límite".

Todo se reduce a: **¿cuánto espacio tengo? ¿cabe lo que quiero escribir?**
