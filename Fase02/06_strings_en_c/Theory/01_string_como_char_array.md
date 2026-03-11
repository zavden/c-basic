# Strings en C: Arrays de `char` con Terminador Nulo

## La verdad sobre los strings en C

En Python, un string es un objeto con métodos (`.upper()`, `.split()`, `len()`). En C, **no existe un tipo "string"**. Lo que llamamos "string" es simplemente un array de `char` que termina en un byte especial: `\0` (el **terminador nulo**, valor numérico 0).

```c
char saludo[] = "Hola";
```

En memoria:

```
Índice:   [0]  [1]  [2]  [3]  [4]
         ┌────┬────┬────┬────┬────┐
         │ 'H'│ 'o'│ 'l'│ 'a'│ \0 │
         └────┴────┴────┴────┴────┘
Bytes:    72   111  108  97    0
```

El compilador añade `\0` automáticamente al final. El string `"Hola"` tiene 4 caracteres visibles pero ocupa **5 bytes** en memoria.

## ¿Por qué el terminador nulo?

En C, no hay un campo `.length` como en Python. Las funciones necesitan una forma de saber **dónde termina** el string. El `\0` es esa señal: las funciones como `printf`, `strlen`, `strcpy` recorren el array carácter a carácter hasta encontrar `\0` y ahí paran.

```c
// Así funciona strlen internamente:
int mi_strlen(const char *s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;  // No cuenta el \0
}
```

Si no hay `\0`, la función sigue leyendo memoria hasta encontrar un 0 por casualidad o hasta crashear. Es un error gravísimo.

## Declaración de strings

```c
// Forma 1: El compilador calcula el tamaño (4 chars + \0 = 5 bytes)
char s1[] = "Hola";

// Forma 2: Tamaño explícito (debe ser >= longitud + 1)
char s2[10] = "Hola";   // {'H','o','l','a','\0',0,0,0,0,0}

// Forma 3: Carácter por carácter (debes poner \0 manualmente)
char s3[] = {'H', 'o', 'l', 'a', '\0'};

// Forma 4: Sin \0 → NO es un string, es solo un array de chars
char no_string[] = {'H', 'o', 'l', 'a'};  // PELIGRO: sin terminador
```

## Comparación con Python

| Aspecto | Python `str` | C "string" |
|---------|-------------|------------|
| Tipo nativo | Sí (`str`) | No (es `char[]`) |
| Inmutable | Sí | Depende (ver módulo siguiente) |
| Longitud | `len(s)` automático | Hay que buscar `\0` (`strlen`) |
| Concatenar | `s1 + s2` | Manual con `strcat`/`snprintf` |
| Comparar | `s1 == s2` | `strcmp(s1, s2)` (== compara direcciones, no contenido) |
| Memoria | Gestionada automáticamente | Tú gestionas el buffer |

La diferencia más peligrosa: en Python, `"hola" == "hola"` compara contenido. En C, `"hola" == "hola"` compara **direcciones de memoria**, no caracteres. Para comparar contenido necesitas `strcmp()`.
