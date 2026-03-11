# Ejemplo 15: Template de proyecto WebGPU (simulado)
# Este es el punto de partida para un proyecto real de WebGPU.
# Por ahora simula la API; en Fase04 se conectará con wgpu-native.

cmake_minimum_required(VERSION 3.10)
project(WebGPUTemplate VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Archivos fuente
set(SOURCES
    src/main.c
    src/wgpu_sim.c
    src/shader_loader.c
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE include/)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion
)

# En un proyecto real, aquí iría:
# find_package(wgpu REQUIRED)
# find_package(glfw3 REQUIRED)
# target_link_libraries(${PROJECT_NAME} PRIVATE wgpu glfw)

# Copiar shaders
file(COPY shaders/ DESTINATION ${CMAKE_BINARY_DIR}/shaders/)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    APP_NAME="${PROJECT_NAME}"
    APP_VERSION="${PROJECT_VERSION}"
)
