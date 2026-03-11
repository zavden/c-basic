# Ejemplo 07: CMake con múltiples archivos y directorios separados
# Estructura: src/ para .c, include/ para .h

cmake_minimum_required(VERSION 3.10)
project(MultiArchivo C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Listar archivos fuente
add_executable(programa
    src/main.c
    src/vector.c
    src/utils.c
)

# Decirle a CMake dónde están los headers
target_include_directories(programa PRIVATE include/)

# Flags de compilación
target_compile_options(programa PRIVATE -Wall -Wextra)

# Enlazar con libmath (para sqrtf)
target_link_libraries(programa PRIVATE m)
