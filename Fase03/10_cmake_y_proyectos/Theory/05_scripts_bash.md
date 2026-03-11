# Scripts de Bash para Automatización

## ¿Por qué scripts?

Los comandos de CMake son varios pasos. Un script los encapsula:

```bash
# Sin script: escribir cada vez
cmake -B build
cmake --build build
./build/mi_programa

# Con script: un solo comando
./run.sh
```

## build.sh: compilar el proyecto

```bash
#!/bin/bash
# build.sh — Compilar el proyecto

set -e  # Salir si algún comando falla

echo "=== Limpiando build anterior ==="
rm -rf build/

echo "=== Configurando con CMake ==="
cmake -B build -DCMAKE_BUILD_TYPE=Debug

echo "=== Compilando ==="
cmake --build build

echo "=== Listo ==="
echo "Ejecutable: ./build/mi_programa"
```

## run.sh: compilar y ejecutar

```bash
#!/bin/bash
# run.sh — Compilar y ejecutar

set -e

# Compilar si es necesario
if [ ! -d "build" ]; then
    cmake -B build
fi
cmake --build build

echo "=== Ejecutando ==="
./build/mi_programa "$@"   # $@ pasa los argumentos del script al programa
```

## Permisos de ejecución

```bash
chmod +x build.sh run.sh   # Dar permiso de ejecución
./build.sh                  # Ahora se puede ejecutar
```

Sin `chmod +x`, el sistema rechaza la ejecución: `Permission denied`.

## Elementos de Bash útiles

### Variables

```bash
PROYECTO="mi_programa"
BUILD_DIR="build"
CC="gcc"
CFLAGS="-Wall -Wextra -std=c11"

$CC $CFLAGS -o $BUILD_DIR/$PROYECTO src/*.c
```

### Condicionales

```bash
if [ -f "build/mi_programa" ]; then
    echo "Ya existe, ejecutando..."
    ./build/mi_programa
else
    echo "No compilado. Ejecuta ./build.sh primero."
fi
```

### Argumentos

```bash
# $0 = nombre del script
# $1 = primer argumento
# $@ = todos los argumentos
# $# = número de argumentos

if [ $# -lt 1 ]; then
    echo "Uso: $0 <archivo_shader>"
    exit 1
fi

echo "Cargando shader: $1"
```

### set -e

```bash
set -e  # Exit on error: si CUALQUIER comando falla, el script se detiene
```

Sin `set -e`, el script continúa después de un error, lo cual puede causar problemas difíciles de diagnosticar.

## Script de Valgrind

```bash
#!/bin/bash
# valgrind_check.sh — Verificar memoria
set -e

cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

echo "=== Verificando con Valgrind ==="
valgrind --leak-check=full --error-exitcode=1 ./build/mi_programa "$@"
echo "=== Sin errores de memoria ==="
```

## Shebang: `#!/bin/bash`

La primera línea (`#!/bin/bash`) le dice al sistema qué intérprete usar:
- `#!/bin/bash` → Bash
- `#!/bin/sh` → Shell POSIX (más portable, menos features)
- `#!/usr/bin/env python3` → Python 3
