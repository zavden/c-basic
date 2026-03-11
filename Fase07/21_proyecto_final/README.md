# 21_proyecto_final

*Proyecto integrador final del curso: una aplicación real en C que combina arquitectura limpia, shaders WGSL, WebGPU y un posible dual-target nativo + web.*

## Objetivo del módulo

Construir un proyecto final publicable que consolide:

- Fundamentos del lenguaje C
- Estructuras, memoria dinámica y File I/O
- Organización profesional con CMake
- Depuración con GDB / Valgrind / Sanitizers
- WebAssembly con Emscripten
- WebGPU con `wgpu-native` y WGSL

## Opciones de proyecto

- **A — Simulador de Partículas**
- **B — Visualizador Matemático**
- **C — Ray Marching**

## Estructura del proyecto

- `include/` — Headers públicos del proyecto
- `src/` — Implementación principal
- `shaders/` — Archivos WGSL
- `assets/` — Texturas, datos u otros recursos
- `web/` — Archivos HTML/JS/CSS para target web
- `scripts/` — Scripts de build, run, deploy, verify
- `docs/` — Notas de arquitectura, decisiones, roadmap interno
- `soluciones/` — Reservado para variantes o referencias futuras

## Estado

Estructura base creada. Implementación pendiente.
