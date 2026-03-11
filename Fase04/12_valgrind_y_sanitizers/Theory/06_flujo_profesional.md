# Flujo Profesional de Desarrollo en C

## El ciclo completo

```
Escribir → Compilar con -Wall -Wextra → Compilar con sanitizers → 
Ejecutar → Corregir → Valgrind → Commit
```

## Nivel 1: Compilación limpia

Antes de todo, asegurarte de que el compilador no reporta warnings:

```bash
gcc -Wall -Wextra -Wpedantic -Wconversion -Wshadow -std=c11 -g programa.c -o programa
```

**Cero warnings** es el objetivo. Los warnings son bugs esperando a ocurrir.

## Nivel 2: Sanitizers en desarrollo

Compilar con ASan + UBSan para cada ejecución durante el desarrollo:

```bash
gcc -g -O0 -Wall -Wextra -std=c11 \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer \
    programa.c -o programa

./programa
```

Si hay un error, el reporte aparece inmediatamente con la línea exacta.

## Nivel 3: Valgrind antes de commit

Antes de considerar el código "terminado":

```bash
# Compilar SIN sanitizers (Valgrind y ASan no son compatibles)
gcc -g -O0 -Wall -Wextra -std=c11 programa.c -o programa

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./programa
```

Objetivo: `ERROR SUMMARY: 0 errors` y `no leaks are possible`.

## Nivel 4: GDB para bugs complejos

Si Valgrind o ASan reportan un error difícil de entender:

```bash
# Con ASan + GDB
gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer programa.c -o programa
gdb ./programa
(gdb) run
# ASan aborta → GDB captura la señal → bt para ver el stack
```

## Makefile profesional integrado

```makefile
CC = gcc
CFLAGS_BASE = -Wall -Wextra -Wpedantic -std=c11
CFLAGS_DEBUG = $(CFLAGS_BASE) -g -O0
CFLAGS_SANITIZE = $(CFLAGS_DEBUG) -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS_RELEASE = $(CFLAGS_BASE) -O2 -DNDEBUG

# Default: debug
CFLAGS = $(CFLAGS_DEBUG)

SRCS = $(wildcard src/*.c)
BIN = programa

all: $(BIN)

$(BIN): $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

# Compilar con sanitizers
sanitize: CFLAGS = $(CFLAGS_SANITIZE)
sanitize: LDFLAGS = -fsanitize=address,undefined
sanitize: $(BIN)

# Ejecutar con Valgrind
valgrind: $(BIN)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(BIN)

# Release
release: CFLAGS = $(CFLAGS_RELEASE)
release: $(BIN)

clean:
	rm -f $(BIN)

.PHONY: all sanitize valgrind release clean
```

## Script de verificación completa

```bash
#!/bin/bash
set -e
echo "=== Paso 1: Compilación limpia ==="
gcc -Wall -Wextra -Wpedantic -Werror -std=c11 -g -O0 src/*.c -o programa

echo "=== Paso 2: Sanitizers ==="
gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer src/*.c -o programa_san
./programa_san

echo "=== Paso 3: Valgrind ==="
gcc -g -O0 src/*.c -o programa_valgrind
valgrind --leak-check=full --error-exitcode=1 ./programa_valgrind

echo "=== Todo OK ==="
rm -f programa programa_san programa_valgrind
```

## Resumen de herramientas

| Herramienta | Cuándo | Qué detecta |
|-------------|--------|-------------|
| `-Wall -Wextra` | Siempre | Problemas en tiempo de compilación |
| ASan (`-fsanitize=address`) | Desarrollo | Buffer overflows, use-after-free, leaks |
| UBSan (`-fsanitize=undefined`) | Desarrollo | Overflow de enteros, division por 0, shifts |
| Valgrind | Pre-commit | Leaks, invalid reads, uninitialized values |
| GDB | Bugs complejos | Inspección interactiva del estado |

## La regla de oro

> **Nunca confíes en que "funciona en mi máquina".**
> Usa las herramientas para verificar que tu código es correcto, no solo que parece funcionar.
