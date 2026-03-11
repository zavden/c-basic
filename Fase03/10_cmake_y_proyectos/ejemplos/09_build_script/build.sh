#!/bin/bash
# build.sh — Compilar el proyecto con CMake
# Uso: ./build.sh [Debug|Release]

set -e  # Salir si algún comando falla

BUILD_TYPE="${1:-Debug}"  # Primer argumento, o Debug por defecto

echo "=== Build: $BUILD_TYPE ==="
echo ""

# Crear directorio de build si no existe
if [ ! -d "build" ]; then
    echo "Configurando CMake..."
    cmake -B build -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
fi

# Compilar
echo "Compilando..."
cmake --build build

echo ""
echo "=== Listo ==="
echo "Ejecutable: ./build/programa"
echo "O usa: ./run.sh"
