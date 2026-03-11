# Ejemplo 13: Estructura profesional completa con CMake
# Este es el template que usarás para proyectos reales.

cmake_minimum_required(VERSION 3.10)
project(ProyectoPro VERSION 1.0.0 LANGUAGES C)

# Estándar C11 obligatorio
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Generar compile_commands.json (útil para IDEs y linters)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Archivos fuente
set(SOURCES
    src/main.c
    src/renderer.c
    src/shader_loader.c
)

# Crear ejecutable
add_executable(${PROJECT_NAME} ${SOURCES})

# Headers
target_include_directories(${PROJECT_NAME} PRIVATE include/)

# Flags de compilación
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wpedantic
    -Wformat=2 -Wconversion
)

# Enlazar librerías del sistema
target_link_libraries(${PROJECT_NAME} PRIVATE m)

# Copiar assets al directorio de build
file(COPY assets/ DESTINATION ${CMAKE_BINARY_DIR}/assets/)

# Información del proyecto (accesible desde C con defines)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_NAME="${PROJECT_NAME}"
    PROJECT_VERSION="${PROJECT_VERSION}"
)

# Mensaje de configuración
message(STATUS "Proyecto: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
