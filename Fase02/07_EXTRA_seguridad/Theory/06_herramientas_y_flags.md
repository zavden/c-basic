# Herramientas y Flags de Seguridad

## Flags de compilación defensivos

### Nivel básico (usar SIEMPRE)

```bash
gcc -Wall -Wextra -std=c11 programa.c
```

- `-Wall`: Activa la mayoría de warnings comunes.
- `-Wextra`: Warnings adicionales (variables no usadas, comparaciones sospechosas).
- `-std=c11`: Estándar C11 (elimina `gets()`, incluye mejoras).

### Nivel intermedio (recomendado para proyectos)

```bash
gcc -Wall -Wextra -Wpedantic -Wformat=2 -Wformat-security \
    -Wconversion -Wsign-conversion -Wshadow \
    -fstack-protector-strong -D_FORTIFY_SOURCE=2 \
    -std=c11 programa.c
```

| Flag | Qué hace |
|------|----------|
| `-Wpedantic` | Warnings de extensiones no estándar |
| `-Wformat=2` | Verificación estricta de printf/scanf |
| `-Wformat-security` | Avisa si el formato no es un literal |
| `-Wconversion` | Avisa en conversiones que pueden perder datos |
| `-Wsign-conversion` | Avisa al mezclar signed/unsigned |
| `-Wshadow` | Avisa si una variable local oculta otra |
| `-fstack-protector-strong` | Stack canaries en funciones con buffers |
| `-D_FORTIFY_SOURCE=2` | Checks de runtime en funciones estándar (strcpy, memcpy, etc.) |

### Nivel máximo (desarrollo y testing)

```bash
gcc -Wall -Wextra -Wpedantic -Werror \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    -g programa.c
```

| Flag | Qué hace |
|------|----------|
| `-Werror` | Trata todos los warnings como errores |
| `-fsanitize=address` | AddressSanitizer: detecta buffer overflow, use-after-free, leaks |
| `-fsanitize=undefined` | UBSan: detecta comportamiento indefinido (signed overflow, null deref) |
| `-fno-omit-frame-pointer` | Mejor información en stack traces |
| `-g` | Incluir información de debug |

## Valgrind

Herramienta de análisis dinámico. No necesita recompilar (pero es mejor con `-g`).

```bash
# Compilar con debug info
gcc -g -Wall programa.c -o programa

# Detectar memory leaks
valgrind --leak-check=full ./programa

# Detectar accesos inválidos y leaks con origen
valgrind --leak-check=full --show-leak-kinds=all \
         --track-origins=yes ./programa
```

Valgrind detecta:
- Memory leaks (bloques no liberados)
- Lectura/escritura fuera de límites
- Uso de memoria no inicializada
- Double free
- Use-after-free

## AddressSanitizer (ASan)

Más rápido que Valgrind (~2x slowdown vs ~20x de Valgrind). Integrado en GCC y Clang.

```bash
gcc -fsanitize=address -g programa.c -o programa
./programa  # ASan imprime un reporte detallado si detecta un error
```

## UndefinedBehaviorSanitizer (UBSan)

Detecta comportamiento indefinido en runtime.

```bash
gcc -fsanitize=undefined -g programa.c -o programa
./programa
```

Detecta: signed overflow, null dereference, shift fuera de rango, division by zero, etc.

## Análisis estático

```bash
# cppcheck (instalar con apt)
cppcheck --enable=all programa.c

# GCC con análisis estático (GCC 10+)
gcc -fanalyzer programa.c
```

## Makefile defensivo recomendado

```makefile
CC=gcc
CFLAGS=-Wall -Wextra -Wpedantic -std=c11 \
       -Wformat=2 -Wformat-security \
       -Wconversion -Wsign-conversion \
       -fstack-protector-strong \
       -D_FORTIFY_SOURCE=2

# Para desarrollo/debug:
DEBUG_FLAGS=-g -fsanitize=address,undefined -fno-omit-frame-pointer

# Para release:
RELEASE_FLAGS=-O2 -DNDEBUG
```
