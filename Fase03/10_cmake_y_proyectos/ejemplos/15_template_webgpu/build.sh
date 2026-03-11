#!/bin/bash
set -e
BUILD_TYPE="${1:-Debug}"
echo "=== WebGPU Template: Build ($BUILD_TYPE) ==="
cmake -B build -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
cmake --build build
echo "=== Listo: ./build/WebGPUTemplate ==="
