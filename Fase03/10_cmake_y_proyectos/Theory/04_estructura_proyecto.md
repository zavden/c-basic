# Estructura Profesional de un Proyecto en C

## La estructura estándar

```
mi_proyecto/
├── CMakeLists.txt       ← Configuración de CMake
├── README.md            ← Documentación del proyecto
├── .gitignore           ← Archivos que Git debe ignorar
├── src/                 ← Código fuente (.c)
│   ├── main.c
│   ├── renderer.c
│   └── shader_loader.c
├── include/             ← Headers públicos (.h)
│   ├── renderer.h
│   └── shader_loader.h
├── assets/              ← Recursos (shaders, texturas, configs)
│   ├── shader.wgsl
│   └── config.ini
├── tests/               ← Tests (si los hay)
│   └── test_renderer.c
├── build/               ← Generado por CMake (NUNCA en git)
└── scripts/             ← Scripts de automatización
    ├── build.sh
    └── run.sh
```

## Reglas de oro

### 1. `src/` solo contiene `.c`

```
src/
├── main.c           ← Punto de entrada
├── renderer.c       ← Implementación
└── shader_loader.c  ← Implementación
```

### 2. `include/` solo contiene `.h`

```
include/
├── renderer.h       ← Interfaz pública
└── shader_loader.h  ← Interfaz pública
```

### 3. `build/` nunca se sube a git

Todo lo generado por el compilador va aquí. Se puede borrar y recrear en cualquier momento:

```bash
rm -rf build/
cmake -B build
cmake --build build
```

### 4. Un `main()` por ejecutable

Si tienes tests o herramientas auxiliares, cada uno tiene su propio `main()` en un archivo separado.

## CMakeLists.txt para esta estructura

```cmake
cmake_minimum_required(VERSION 3.10)
project(MiProyecto C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Buscar todos los .c en src/ (excepto main.c para tests)
file(GLOB SOURCES src/*.c)

add_executable(mi_programa ${SOURCES})
target_include_directories(mi_programa PRIVATE include/)
target_compile_options(mi_programa PRIVATE -Wall -Wextra)

# Copiar assets al directorio de build
file(COPY assets/ DESTINATION ${CMAKE_BINARY_DIR}/assets/)
```

## ¿Por qué separar src/ e include/?

1. **Claridad**: sabes dónde buscar la interfaz (.h) y la implementación (.c).
2. **Reutilización**: puedes distribuir los .h como API pública.
3. **Compilación**: `target_include_directories` apunta a include/.
4. **Convención**: toda la industria usa esta estructura.

## Comparación con Python

```
# Python típico
mi_proyecto/
├── setup.py / pyproject.toml
├── mi_paquete/
│   ├── __init__.py
│   ├── main.py
│   └── utils.py
├── tests/
└── README.md

# C típico
mi_proyecto/
├── CMakeLists.txt
├── src/
│   ├── main.c
│   └── utils.c
├── include/
│   └── utils.h
├── tests/
└── README.md
```

La diferencia clave: en Python los archivos `.py` son interfaz E implementación. En C, los `.h` (interfaz) y `.c` (implementación) están separados.
