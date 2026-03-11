#!/bin/bash
# build.sh — Compilar el proyecto profesional
set -e

BUILD_TYPE="${1:-Debug}"

echo "=== Compilando ProyectoPro ($BUILD_TYPE) ==="
cmake -B build -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
cmake --build build
echo "=== Listo: ./build/ProyectoPro ==="
