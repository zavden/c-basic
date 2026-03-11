# Ejemplo 08: CMake con flags de compilación avanzados
# Demuestra configuración de Debug/Release y flags de seguridad.

cmake_minimum_required(VERSION 3.10)
project(CMakeFlags C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(programa main.c)

# Flags para TODOS los modos
target_compile_options(programa PRIVATE
    -Wall -Wextra -Wpedantic
    -Wformat=2 -Wformat-security
    -Wconversion -Wshadow
)

# Flags específicos por modo de build
# Debug: sin optimización, con sanitizers
target_compile_options(programa PRIVATE
    $<$<CONFIG:Debug>:-O0 -g -DDEBUG_MODE -fsanitize=address,undefined>
)
target_link_options(programa PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
)

# Release: optimizado, sin debug
target_compile_options(programa PRIVATE
    $<$<CONFIG:Release>:-O2>
)

# Uso:
#   cmake -B build -DCMAKE_BUILD_TYPE=Debug
#   cmake -B build -DCMAKE_BUILD_TYPE=Release
