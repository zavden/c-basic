# Ejemplo 06: CMakeLists.txt mínimo
# Tres líneas es todo lo que necesitas para un programa simple.

cmake_minimum_required(VERSION 3.10)
project(HolaCMake C)

# Crear ejecutable a partir de main.c
add_executable(hola_cmake main.c)

# Flags de compilación
target_compile_options(hola_cmake PRIVATE -Wall -Wextra)

# Estándar C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
