# ¿Qué es WebAssembly?

## Definición

**WebAssembly (Wasm)** es un formato binario de bajo nivel que todos los navegadores modernos ejecutan a velocidad casi nativa. Es como un "lenguaje máquina universal" para la web.

```
Tu código C → compilador (emcc) → .wasm (bytecode) → navegador lo ejecuta
```

## ¿Por qué importa?

JavaScript es el único lenguaje que los navegadores ejecutan nativamente. Pero JavaScript es lento para ciertas tareas:
- Simulaciones físicas
- Procesamiento de imágenes/audio
- Criptografía
- Motores de videojuegos
- Cálculos científicos

WebAssembly permite ejecutar código C (y C++, Rust, Go...) **dentro del navegador** a velocidad comparable a un ejecutable nativo.

## Comparación

| Aspecto | JavaScript | WebAssembly |
|---------|-----------|-------------|
| Tipo | Interpretado/JIT | Bytecode compilado |
| Velocidad | Rápido para UI | Casi nativo para cómputo |
| Tipado | Dinámico | Estático (i32, f64...) |
| Memoria | Garbage collector | Manual (como C) |
| Origen | Escrito a mano | Compilado desde C/C++/Rust |

## Historia breve

1. **asm.js** (2013): subconjunto de JavaScript optimizable. Mozilla demostró que C compilado a JS podía ser rápido.
2. **WebAssembly** (2017): formato binario estándar. Más compacto y rápido que asm.js.
3. **Hoy**: soportado en Chrome, Firefox, Safari, Edge. Usado en juegos (Unity), aplicaciones (Figma, AutoCAD), y más.

## El flujo completo

```
                         emcc (Emscripten)
programa.c  ──────────→  programa.wasm    (bytecode)
                          programa.js      (glue code: conecta Wasm con el navegador)
                          programa.html    (página que carga todo)

                         navegador
programa.wasm ─────────→  WebAssembly VM   (dentro del navegador)
                          ↓
                          Ejecución casi nativa
```

## ¿Qué NO es WebAssembly?

- **No es un lenguaje de programación**: no escribes código Wasm a mano. Compilas desde C.
- **No reemplaza JavaScript**: Wasm y JS se complementan. JS maneja el DOM y la UI; Wasm hace el cómputo pesado.
- **No tiene acceso directo al DOM**: necesita JavaScript como puente (lo veremos en Módulo 14).
- **No es inseguro**: ejecuta en un sandbox igual que JavaScript.

## Relación con lo que ya sabes

Todo lo que aprendiste en C aplica directamente:
- **Punteros** (Fase 2): Wasm usa memoria lineal, un gran array de bytes. Tus punteros son offsets en ese array.
- **Structs** (Fase 3): se mapean igual en la memoria lineal.
- **malloc/free** (Fase 2): funcionan en Wasm, Emscripten los implementa sobre la memoria lineal.
- **printf** (Fase 1): Emscripten lo redirige a `console.log` del navegador.
