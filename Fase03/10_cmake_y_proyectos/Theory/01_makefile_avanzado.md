# Makefile Avanzado

## Más allá de `gcc main.c`

Hasta ahora hemos usado un Makefile simple con una sola regla de patrón. Pero en proyectos reales con múltiples archivos fuente, necesitas:
- Variables para no repetir flags.
- Compilación separada (`.c` → `.o` → ejecutable).
- Detección automática de cambios (solo recompilar lo necesario).

## Variables

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LDFLAGS = -lm

SRC = main.c utils.c math_ops.c
OBJ = $(SRC:.c=.o)     # Sustituye .c por .o: main.o utils.o math_ops.o
BIN = mi_programa

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN)
```

### Variables predefinidas

| Variable | Significado | Ejemplo |
|----------|-------------|---------|
| `$@` | El target (lo que se está construyendo) | `main.o` |
| `$<` | La primera dependencia | `main.c` |
| `$^` | Todas las dependencias | `main.o utils.o` |
| `$*` | El "stem" del patrón `%` | `main` (de `%.o: %.c`) |

## Compilación separada

```
main.c  ──→  main.o  ──┐
utils.c ──→  utils.o  ──┼──→  programa
math.c  ──→  math.o  ──┘
```

Ventaja: si cambias `utils.c`, solo se recompila `utils.o` y se reenlaza. No se recompilan `main.o` ni `math.o`.

```makefile
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@    # -c = compilar sin enlazar

programa: main.o utils.o math.o
	$(CC) $^ -o $@ $(LDFLAGS)       # Enlazar los .o
```

## Dependencias de headers

```makefile
# Si utils.h cambia, recompilar todo lo que lo incluye
main.o: main.c utils.h
utils.o: utils.c utils.h
```

O con generación automática:
```makefile
CFLAGS += -MMD -MP      # GCC genera archivos .d con dependencias
-include $(OBJ:.o=.d)   # Incluir las dependencias generadas
```

## Targets especiales

```makefile
.PHONY: all clean install

all: $(BIN)              # Target por defecto

clean:
	rm -f $(OBJ) $(BIN) *.d

install: $(BIN)
	cp $(BIN) /usr/local/bin/
```

`.PHONY` indica que estos targets no son archivos reales.

## Condicionales y debug/release

```makefile
DEBUG ?= 0
ifeq ($(DEBUG), 1)
    CFLAGS += -g -O0 -fsanitize=address
else
    CFLAGS += -O2
endif

# Uso: make DEBUG=1
```
