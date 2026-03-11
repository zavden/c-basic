# Artefactos Generados por emcc

## Los 3 archivos

Cuando compilas con `emcc programa.c -o programa.html`, se generan 3 archivos:

### 1. `programa.wasm` — El bytecode

- Formato binario compacto (no legible).
- Contiene tu código C compilado a instrucciones WebAssembly.
- Es lo que el navegador ejecuta a velocidad casi nativa.
- Tamaño típico: unos pocos KB para programas simples.

```bash
file programa.wasm
# programa.wasm: WebAssembly (wasm) binary module version 0x1 (MVP)

ls -lh programa.wasm
# ~10-50 KB para un programa simple
```

### 2. `programa.js` — El glue code

- JavaScript generado automáticamente por Emscripten.
- Hace de puente entre el `.wasm` y las APIs del navegador.
- Responsabilidades:
  - Cargar y compilar el `.wasm`.
  - Configurar la memoria lineal.
  - Implementar `printf` → `console.log`.
  - Implementar el filesystem virtual.
  - Manejar `main()` y el event loop.
- Tamaño: ~100-300 KB (se puede reducir con `--closure 1`).

### 3. `programa.html` — La shell HTML

- Página HTML que carga el `.js` (que a su vez carga el `.wasm`).
- Emscripten provee una shell por defecto con:
  - Un canvas para gráficos.
  - Un textarea para output de `printf`.
  - Controles de estado (loading, running).
- Puedes reemplazarla con tu propio HTML (shell personalizado).

## Modos de salida

```bash
# Modo 1: HTML completo (3 archivos)
emcc programa.c -o programa.html
# → programa.html + programa.js + programa.wasm

# Modo 2: Solo JS + Wasm (2 archivos)
emcc programa.c -o programa.js
# → programa.js + programa.wasm
# Tú provees el HTML que carga programa.js

# Modo 3: Solo Wasm (1 archivo) — standalone
emcc programa.c -o programa.wasm
# → programa.wasm
# Para uso con la API WebAssembly de JavaScript directamente
```

## Inspeccionar el .wasm

```bash
# Ver las secciones del módulo
wasm-objdump -h programa.wasm

# Ver las funciones exportadas
wasm-objdump -x programa.wasm | grep "Export"

# Desensamblar (ver instrucciones Wasm)
wasm-objdump -d programa.wasm | head -50

# Versión legible (formato WAT = WebAssembly Text)
wasm2wat programa.wasm -o programa.wat
cat programa.wat
```

Nota: `wasm-objdump` y `wasm2wat` vienen con el paquete `wabt` (WebAssembly Binary Toolkit):
```bash
sudo apt install wabt
```

## Tamaño de los artefactos

| Programa | `.wasm` | `.js` | `.html` |
|----------|---------|-------|---------|
| Hello World | ~10 KB | ~100 KB | ~100 KB |
| Con malloc | ~15 KB | ~120 KB | ~100 KB |
| Con math.h | ~20 KB | ~120 KB | ~100 KB |
| Con -Os | ~5 KB | ~60 KB | ~100 KB |
| Con -Os --closure 1 | ~5 KB | ~30 KB | ~100 KB |

El `.js` (glue code) es lo más grande. Para producción, usar `-Os --closure 1` reduce significativamente el tamaño total.

## Diagrama de carga en el navegador

```
Navegador abre programa.html
    ↓
programa.html carga programa.js via <script>
    ↓
programa.js hace fetch("programa.wasm")
    ↓
WebAssembly.instantiate(wasmBytes, imports)
    ↓
Se crea la memoria lineal (un ArrayBuffer grande)
    ↓
Se ejecuta main() dentro del módulo Wasm
    ↓
printf("Hola") → JS intercepta → console.log("Hola")
```
