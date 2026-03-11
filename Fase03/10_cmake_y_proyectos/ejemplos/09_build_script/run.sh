#!/bin/bash
# run.sh — Compilar (si es necesario) y ejecutar
# Uso: ./run.sh [argumentos para el programa]

set -e

# Compilar
./build.sh Debug > /dev/null 2>&1 || ./build.sh Debug

# Ejecutar, pasando todos los argumentos
echo "=== Ejecutando ==="
./build/programa "$@"
