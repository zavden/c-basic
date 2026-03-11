# CMake: El Estándar de la Industria

## ¿Por qué CMake?

Makefile funciona, pero tiene limitaciones:
- Sintaxis arcana y propensa a errores.
- No es portable entre sistemas (Linux, Mac, Windows).
- No detecta dependencias automáticamente.
- Difícil integrar librerías externas.

**CMake** genera Makefiles (o proyectos de Visual Studio, Ninja, etc.) a partir de un archivo de configuración más legible.

## CMakeLists.txt mínimo

```cmake
cmake_minimum_required(VERSION 3.10)
project(MiPrograma C)

add_executable(mi_programa main.c)
```

Tres líneas. Eso es todo para un programa de un solo archivo.

## Comandos básicos

```bash
# 1. Configurar (genera Makefile en build/)
cmake -B build

# 2. Compilar
cmake --build build

# 3. Ejecutar
./build/mi_programa
```

La carpeta `build/` contiene todos los archivos generados. **Nunca** se sube a git.

## CMake con múltiples archivos

```cmake
cmake_minimum_required(VERSION 3.10)
project(MiPrograma C)

add_executable(mi_programa
    src/main.c
    src/utils.c
    src/math_ops.c
)

target_include_directories(mi_programa PRIVATE include/)
```

## Flags de compilación

```cmake
# Equivalente a gcc -Wall -Wextra -std=c11
target_compile_options(mi_programa PRIVATE -Wall -Wextra)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
```

## Enlazar librerías

```cmake
# Librerías del sistema (como -lm)
target_link_libraries(mi_programa PRIVATE m)

# Librerías externas
find_package(glfw3 REQUIRED)
target_link_libraries(mi_programa PRIVATE glfw)
```

## Variables útiles

```cmake
set(CMAKE_BUILD_TYPE Debug)        # Debug, Release, RelWithDebInfo
set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # Para IDEs y linters
```

## Estructura de proyecto con CMake

```
mi_proyecto/
├── CMakeLists.txt
├── src/
│   ├── main.c
│   └── utils.c
├── include/
│   └── utils.h
├── build/          ← GENERADO, en .gitignore
├── .gitignore
└── README.md
```

## Comparación Make vs CMake

| Aspecto | Makefile | CMake |
|---------|---------|-------|
| Sintaxis | Tabs obligatorios, `$@` | Legible, descriptiva |
| Portable | Solo Unix/Linux | Windows, Mac, Linux |
| Dependencias | Manual o -MMD | Automáticas |
| Librerías externas | Manual (-L, -l) | `find_package` |
| IDEs | No integrado | Visual Studio, CLion, etc. |
| Estándar industria | Proyectos pequeños | Proyectos medianos/grandes |

## Conexión con WebGPU

Los proyectos de WebGPU usan CMake para:
- Descargar y compilar `wgpu-native` o `Dawn`.
- Configurar GLFW para la ventana.
- Manejar la compilación multiplataforma.

```cmake
# Ejemplo real de proyecto WebGPU
find_package(wgpu REQUIRED)
find_package(glfw3 REQUIRED)
target_link_libraries(mi_app PRIVATE wgpu glfw)
```
