# Instalar Emscripten SDK

## ¿Qué es Emscripten?

Emscripten es un compilador que transforma código C/C++ en WebAssembly. Usa LLVM internamente:

```
C  →  Clang/LLVM frontend  →  LLVM IR  →  wasm backend  →  .wasm
```

El comando principal es `emcc`, que se usa como reemplazo de `gcc`:

```bash
gcc programa.c -o programa       # Ejecutable nativo
emcc programa.c -o programa.html # Página web con Wasm
```

## Instalación en Debian/Ubuntu

```bash
# 1. Clonar el SDK
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

# 2. Instalar la última versión
./emsdk install latest

# 3. Activar la versión instalada
./emsdk activate latest

# 4. Configurar las variables de entorno (hacer en CADA terminal)
source ./emsdk_env.sh
```

## Verificar la instalación

```bash
emcc --version
# emcc (Emscripten gcc/clang-like replacement) 3.x.x
# (debe mostrar versión sin errores)

emcc --check
# (verifica que todas las dependencias están OK)
```

## Hacer permanente el PATH

Para no tener que ejecutar `source emsdk_env.sh` cada vez:

```bash
# Agregar al final de ~/.bashrc (o ~/.zshrc)
echo 'source /ruta/completa/a/emsdk/emsdk_env.sh' >> ~/.bashrc
```

## Estructura del SDK

```
emsdk/
├── emsdk              ← Script principal
├── upstream/
│   ├── emscripten/    ← emcc, emrun, em++ y herramientas
│   └── bin/           ← clang, wasm-ld, wasm-opt
└── .emscripten        ← Configuración
```

## Herramientas incluidas

| Herramienta | Qué hace |
|-------------|----------|
| `emcc` | Compilador C → Wasm (reemplazo de gcc) |
| `em++` | Compilador C++ → Wasm (reemplazo de g++) |
| `emrun` | Servidor web local + lanza navegador |
| `emconfigure` | Wrapper para `./configure` de proyectos autotools |
| `emmake` | Wrapper para `make` con toolchain de Emscripten |

## Primer test rápido

```bash
# Crear un archivo mínimo
echo '#include <stdio.h>
int main() { printf("Hola desde Wasm!\n"); return 0; }' > test.c

# Compilar
emcc test.c -o test.html

# Servir (los .wasm NO se pueden abrir como archivo local)
emrun test.html
# o
python3 -m http.server 8080
# → abrir http://localhost:8080/test.html
```

## Nota sobre macOS

En macOS, Emscripten también funciona. La instalación es idéntica. Sin embargo, el target de ejecución es siempre el **navegador**, no la máquina local. El código compilado con `emcc` no genera un ejecutable nativo de macOS; genera archivos `.wasm` + `.js` + `.html` que se ejecutan en cualquier navegador moderno.
