# WASI: WebAssembly System Interface

## ¿Qué es WASI?

**WASI** (WebAssembly System Interface) es un estándar que permite ejecutar WebAssembly **fuera del navegador**, con acceso controlado al sistema operativo.

```
                 Navegador
Wasm en web:     JS Runtime → APIs del navegador (DOM, fetch, canvas)

                 wasmtime / wasmer / wasm3
Wasm con WASI:   WASI Runtime → APIs del SO (archivos, stdout, reloj)
```

## ¿Por qué importa?

Con WASI, tu código C compilado a Wasm puede:
- Ejecutarse en la terminal (como un ejecutable normal)
- Acceder a archivos del disco (con permisos explícitos)
- Leer stdin / escribir stdout
- Funcionar en cualquier SO sin recompilar

Es como tener un "ejecutable universal":

```
programa.c → programa.wasm → ejecuta en:
  - Linux (x86, ARM)
  - macOS
  - Windows
  - Navegador web
  - Servidores edge (Cloudflare Workers, etc.)
```

## Runtimes WASI

| Runtime | Lenguaje | Característica |
|---------|----------|----------------|
| **wasmtime** | Rust | Referencia oficial (Bytecode Alliance) |
| **wasmer** | Rust | Universal, soporta múltiples backends |
| **wasm3** | C | Interpretador, muy rápido en iniciar |
| **WasmEdge** | C++ | Optimizado para edge/cloud |

### Instalar wasmtime

```bash
curl https://wasmtime.dev/install.sh -sSf | bash
```

### Instalar wasmer

```bash
curl https://get.wasmer.io -sSfL | sh
```

## Compilar C para WASI

### Con Emscripten (standalone)

```bash
emcc programa.c -o programa.wasm -s STANDALONE_WASM -s PURE_WASI
```

### Con clang + wasi-sdk (más directo)

```bash
# Instalar wasi-sdk
# https://github.com/WebAssembly/wasi-sdk/releases

# Compilar
/opt/wasi-sdk/bin/clang programa.c -o programa.wasm
```

### Ejecutar

```bash
wasmtime programa.wasm
# o
wasmer programa.wasm
```

## Modelo de seguridad: Capabilities

WASI usa un modelo de **capabilities**: el programa solo puede acceder a lo que le permitas explícitamente:

```bash
# Sin permisos de archivos (solo stdout)
wasmtime programa.wasm

# Dar acceso de lectura a un directorio
wasmtime --dir=/datos programa.wasm

# Dar acceso de lectura/escritura
wasmtime --dir=/datos::/ programa.wasm

# Mapear directorios
wasmtime --mapdir=/app::/mi/directorio programa.wasm
```

Esto es mucho más seguro que un ejecutable nativo, que tiene acceso completo al sistema.

## Ejemplo práctico

```c
// programa.c
#include <stdio.h>

int main() {
  printf("Hola desde WASI!\n");

  // Leer un archivo (solo si se dio permiso con --dir)
  FILE *f = fopen("/datos/config.txt", "r");
  if (f) {
    char linea[256];
    while (fgets(linea, sizeof(linea), f))
      printf("  %s", linea);
    fclose(f);
  } else {
    printf("No se pudo abrir /datos/config.txt\n");
    printf("Ejecuta con: wasmtime --dir=/ruta/datos programa.wasm\n");
  }

  return 0;
}
```

## WASI vs Emscripten vs Nativo

| Aspecto | Nativo (gcc) | Emscripten (web) | WASI |
|---------|-------------|-----------------|------|
| Dónde ejecuta | Tu SO | Navegador | Cualquier runtime WASI |
| Acceso a archivos | Completo | Virtual (--preload) | Con permisos explícitos |
| Portabilidad | Recompilar por SO | Universal (web) | Universal (WASI) |
| Seguridad | Sin sandbox | Sandbox del navegador | Sandbox WASI |
| Performance | Nativa | ~90% nativa | ~90% nativa |
| I/O | stdin/stdout/archivos | console.log / DOM | stdin/stdout/archivos |

## Estado actual

WASI está en desarrollo activo. La versión actual (preview1) soporta:
- ✅ stdout/stderr
- ✅ Leer/escribir archivos (con permisos)
- ✅ Variables de entorno
- ✅ Argumentos de línea de comandos
- ✅ Reloj/tiempo
- ⚠️ Sockets de red (en progreso)
- ⚠️ Threads (en progreso)

Para este curso, WASI es un concepto a conocer. El foco práctico está en Wasm dentro del navegador con Emscripten.
