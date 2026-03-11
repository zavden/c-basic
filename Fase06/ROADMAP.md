# 📌 ROADMAP FASE 06: GPU Programming — WebGPU con wgpu-native

**Objetivo de la Fase**: Escribir código C que se comunica directamente con la GPU usando WebGPU, primero de forma nativa con `wgpu-native` y después como base para builds compatibles con navegador. Esta fase conecta structs, callbacks, File I/O, CMake y depuración con programación gráfica y de cómputo real.

---

## 📂 Módulo 16: `16_wgpu_setup`
*Instalación, contexto y modelo mental de inicialización de WebGPU en C.*

### 1. 📖 Teoría (`Theory/`)
- *Pendiente de implementar*

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
- *Pendiente de implementar*

### 3. 🎯 Ejercicios (`ejercicios/`)
- *Pendiente de implementar*

---

## 📂 Módulo 17: `17_wgpu_superficie_y_swapchain`
*Crear ventana, surface, configuración de presentación y primer render loop.*

### 1. 📖 Teoría (`Theory/`)
- *Pendiente de implementar*

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
- *Pendiente de implementar*

### 3. 🎯 Ejercicios (`ejercicios/`)
- *Pendiente de implementar*

---

## 📂 Módulo 18: `18_wgpu_triangle`
*Vertex buffers, WGSL, pipeline de render y el triángulo fundamental.*

### 1. 📖 Teoría (`Theory/`)
- *Pendiente de implementar*

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
- *Pendiente de implementar*

### 3. 🎯 Ejercicios (`ejercicios/`)
- *Pendiente de implementar*

---

## 📂 Módulo 19: `19_wgpu_uniforms_y_texturas`
*Uniform buffers, bind groups, texturas, samplers y matrices 4x4 en C.*

### 1. 📖 Teoría (`Theory/`)
- *Pendiente de implementar*

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
- *Pendiente de implementar*

### 3. 🎯 Ejercicios (`ejercicios/`)
- *Pendiente de implementar*

---

## 📂 Módulo 20: `20_wgpu_compute`
*Compute shaders, GPGPU, lectura de buffers y puente con Emscripten/WebGPU web.*

### 1. 📖 Teoría (`Theory/`)
- *Pendiente de implementar*

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
- *Pendiente de implementar*

### 3. 🎯 Ejercicios (`ejercicios/`)
- *Pendiente de implementar*

---

## 🗂️ Estructura de cada módulo

```text
0N_nombre_modulo/
├── README.md
├── Theory/
│   ├── 01_tema.md
│   └── ...
├── ejemplos/
│   ├── 01_ejemplo/
│   │   ├── src/
│   │   ├── include/
│   │   ├── shaders/
│   │   ├── assets/
│   │   ├── CMakeLists.txt
│   │   └── build.sh
│   └── ...
├── ejercicios/
│   ├── 01_ejercicio/
│   └── ...
├── soluciones/
│   └── .gitkeep
└── Makefile
```

**Nota**: En esta fase muchos ejemplos serán mini-proyectos multi-archivo con `src/`, `include/`, `shaders/`, `assets/`, `CMakeLists.txt` y scripts de build, siguiendo el estilo profesional preparado en Fase 03.
