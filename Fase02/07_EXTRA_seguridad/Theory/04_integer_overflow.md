# Integer Overflow: Cuando los Números Mienten

## El problema

Los enteros en C tienen un rango fijo determinado por su tamaño en bits:

| Tipo | Bits | Rango (signed) | Rango (unsigned) |
|------|------|----------------|-----------------|
| `char` | 8 | -128 a 127 | 0 a 255 |
| `short` | 16 | -32768 a 32767 | 0 a 65535 |
| `int` | 32 | -2^31 a 2^31-1 (~±2 mil millones) | 0 a ~4 mil millones |
| `long long` | 64 | -2^63 a 2^63-1 | 0 a ~18 trillones |

Cuando un cálculo excede el rango, el valor **se desborda** silenciosamente:

```c
int x = 2147483647;  // INT_MAX
x = x + 1;           // Se desborda a -2147483648 (signed overflow = UB)

unsigned int y = 0;
y = y - 1;            // Se desborda a 4294967295 (unsigned overflow = definido)
```

**Signed overflow es comportamiento indefinido en C.** Unsigned overflow es definido (wrapping aritmético).

## ¿Por qué es un problema de seguridad?

### Caso 1: Reserva de memoria insuficiente

```c
int n = user_input;              // El usuario envía 1073741824 (2^30)
int size = n * sizeof(int);      // 2^30 * 4 = 2^32 = OVERFLOW → size = 0
char *buf = malloc(size);        // malloc(0) devuelve un puntero válido pero de 0 bytes
// Después, el código escribe n ints en buf → buffer overflow masivo
```

### Caso 2: Verificación de límites burlada

```c
int offset = user_input;         // El usuario envía -1
if (offset < buffer_size) {      // -1 < 1000 → TRUE (pasa la verificación)
    buffer[offset] = 'X';        // Escribe ANTES del buffer → corrupción
}
```

### Caso 3: Conversión signed/unsigned

```c
int len = -1;                    // Negativo
if (len < MAX_SIZE) {            // -1 < MAX → pasa la verificación
    memcpy(dest, src, len);      // len se convierte a size_t (unsigned)
    // -1 como unsigned = 4294967295 → copia 4 GB → crash
}
```

## Prevención

### 1. Verificar ANTES de la operación

```c
#include <limits.h>

// Verificar suma antes de hacerla
if (a > 0 && b > INT_MAX - a) {
    // a + b desbordaría
}

// Verificar multiplicación antes de hacerla
if (a != 0 && b > INT_MAX / a) {
    // a * b desbordaría
}
```

### 2. Usar tipos suficientemente grandes

```c
// MAL: puede desbordar con n grande
int size = n * sizeof(int);

// BIEN: usar size_t (unsigned, 64 bits en x86-64)
size_t size = (size_t)n * sizeof(int);
```

### 3. Nunca mezclar signed y unsigned sin cuidado

```c
int len = get_length();
if (len < 0) {
    // Manejar error
    return;
}
// Ahora es seguro usar len como size_t
memcpy(dest, src, (size_t)len);
```

### 4. Flags del compilador

```bash
# Warnings para conversiones peligrosas
gcc -Wconversion -Wsign-conversion programa.c

# Sanitizer de overflow en desarrollo
gcc -fsanitize=undefined -fsanitize=integer programa.c
```

## Comparación con Python

En Python, `int` tiene precisión arbitraria: nunca se desborda. En C, **tú** debes verificar que los cálculos no excedan el rango.
