# Limitaciones y Sandbox de WebAssembly

## El sandbox de seguridad

WebAssembly se ejecuta dentro del **mismo sandbox que JavaScript**: no puede hacer nada que JavaScript no pueda hacer. Esto es intencional por seguridad.

```
┌─────────────────────────────────┐
│         Navegador               │
│  ┌───────────────────────────┐  │
│  │     Sandbox (mismo que JS)│  │
│  │  ┌─────────┐ ┌─────────┐ │  │
│  │  │  Wasm   │ │   JS    │ │  │
│  │  │ (tu C)  │↔│ (glue)  │ │  │
│  │  └─────────┘ └─────────┘ │  │
│  │                           │  │
│  │  Memoria lineal (ArrayBuffer)│
│  └───────────────────────────┘  │
└─────────────────────────────────┘
     ↕ No acceso directo a:
  - Sistema de archivos real
  - Red (sockets raw)
  - Hardware (excepto via APIs web)
  - Otros procesos
```

## Qué SÍ funciona en Wasm

| Funcionalidad | Cómo funciona |
|---------------|---------------|
| `printf` | Redirigido a `console.log` por Emscripten |
| `malloc` / `free` | Sobre la memoria lineal (ArrayBuffer) |
| `math.h` (`sin`, `sqrt`, etc.) | Compiladas a Wasm directamente |
| `string.h` (`strlen`, `memcpy`) | Compiladas a Wasm |
| Structs, enums, unions | Igual que en C nativo |
| Punteros | Son offsets en la memoria lineal |
| Aritmética | Instrucciones Wasm nativas |

## Qué NO funciona (o funciona distinto)

| Funcionalidad | En C nativo | En Wasm |
|---------------|-------------|---------|
| `fopen` / `fread` | Lee archivos reales | Filesystem virtual o `--preload-file` |
| `socket` | Conexiones de red | No disponible (usar fetch via JS) |
| `fork` / `exec` | Crear procesos | No disponible |
| `pthreads` | Threads nativos | SharedArrayBuffer + Web Workers (limitado) |
| `system()` | Ejecutar comandos | No disponible |
| `signal()` | Señales POSIX | No disponible |
| Acceso a hardware | Via syscalls | Solo via APIs web (WebGPU, WebAudio...) |

## Memoria lineal

La "RAM" de tu programa Wasm es un solo `ArrayBuffer` de JavaScript:

```
Memoria lineal (ej: 16 MB)
┌──────────────────────────────────────────┐
│ Stack │ Heap (malloc) │ Data │ ... libre  │
└──────────────────────────────────────────┘
0       ↑               ↑                  16MB
     stack_ptr       heap_ptr
```

- **Tus punteros C** son offsets (números enteros) dentro de este ArrayBuffer.
- `malloc` reserva espacio en la zona del heap.
- El stack crece desde el otro extremo.
- Por defecto, Emscripten asigna 16 MB. Puedes cambiar:
  ```bash
  emcc programa.c -o programa.html -s TOTAL_MEMORY=67108864  # 64 MB
  emcc programa.c -o programa.html -s ALLOW_MEMORY_GROWTH=1  # Crecimiento dinámico
  ```

## Filesystem virtual de Emscripten

Emscripten implementa un filesystem virtual en memoria para que `fopen`/`fread` funcionen:

```bash
# Empaquetar archivos reales en el filesystem virtual
emcc programa.c -o programa.html --preload-file datos.txt

# En tu código C:
FILE *f = fopen("datos.txt", "r");  // Lee del FS virtual, no del disco real
```

Los archivos se empaquetan en un archivo `.data` que se carga junto con el `.wasm`.

## Tamaño del binario

El binario Wasm incluye todo lo que tu programa usa de la libc:
- Si solo usas `printf` → ~10 KB
- Si usas `malloc` + `printf` → ~15 KB
- Si usas `stdio.h` + `math.h` + `string.h` → ~30 KB

Para minimizar:
```bash
emcc -Os -s NO_FILESYSTEM=1 programa.c -o programa.js  # Sin FS virtual
```

## Resumen práctico

Para esta fase (aprendizaje), las limitaciones no son un problema:
- `printf` funciona → puedes verificar output.
- `malloc`/`free` funcionan → puedes usar memoria dinámica.
- Structs y punteros funcionan → todo lo de Fase 2-3 aplica.
- La limitación principal (no acceso a archivos reales) se maneja con `--preload-file`.

Las limitaciones se vuelven relevantes en producción, donde hay que diseñar la comunicación entre C (Wasm) y JavaScript (DOM/APIs web), que es exactamente lo que veremos en el Módulo 14.
