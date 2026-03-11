# Compilar con Información de Depuración

## El flag `-g`

Para que GDB pueda mostrar nombres de variables, funciones y líneas de código, necesitas compilar con `-g`:

```bash
gcc -g -Wall -Wextra -std=c11 programa.c -o programa
```

Sin `-g`, GDB solo muestra direcciones de memoria crudas. Con `-g`, muestra el código fuente línea por línea.

## ¿Qué hace `-g`?

Agrega una tabla de símbolos al ejecutable:
- Nombres de variables y sus tipos.
- Nombres de funciones y sus parámetros.
- Mapeo de direcciones de memoria a líneas de código fuente.
- Información sobre archivos fuente.

```bash
# Sin -g: el ejecutable es más pequeño, sin info de debug
gcc programa.c -o programa
ls -la programa    # ~16KB

# Con -g: más grande, con info de debug
gcc -g programa.c -o programa
ls -la programa    # ~20KB+ (la diferencia es la tabla de símbolos)
```

## Optimización vs Depuración

```bash
# NUNCA mezclar -O2 con -g para depurar
gcc -g -O2 programa.c -o programa  # ¡MAL para depurar!
# El optimizador reordena código, elimina variables, inline funciones.
# GDB muestra cosas que no tienen sentido.

# Para depurar: -O0 (sin optimizar)
gcc -g -O0 programa.c -o programa  # BIEN

# Para release: -O2 sin -g
gcc -O2 programa.c -o programa     # BIEN
```

## Flags recomendados para depuración

```bash
# Debug completo
gcc -g -O0 -Wall -Wextra -std=c11 programa.c -o programa

# Debug + sanitizers (máxima detección de errores)
gcc -g -O0 -Wall -Wextra -std=c11 -fsanitize=address,undefined programa.c -o programa
```

## En Makefile

```makefile
DEBUG ?= 0
ifeq ($(DEBUG), 1)
    CFLAGS = -g -O0 -Wall -Wextra -std=c11
else
    CFLAGS = -O2 -Wall -Wextra -std=c11 -DNDEBUG
endif
```

```bash
make DEBUG=1    # Compilar para depuración
make            # Compilar para release
```

## En CMake

```cmake
# CMake maneja Debug/Release automáticamente
cmake -B build -DCMAKE_BUILD_TYPE=Debug    # -g -O0
cmake -B build -DCMAKE_BUILD_TYPE=Release  # -O2
```

## Verificar que `-g` está activo

```bash
file programa
# Con -g: "programa: ELF 64-bit ... with debug_info, not stripped"
# Sin -g: "programa: ELF 64-bit ... not stripped" (sin debug_info)
```
