# Control de Memoria en WebAssembly

## Memoria lineal por defecto

Emscripten asigna un tamaño fijo de memoria lineal al compilar:

```bash
# Por defecto: 16 MB (16777216 bytes)
emcc programa.c -o programa.html
```

Esta memoria es un `ArrayBuffer` de JavaScript que contiene:
- **Stack** (parte superior): variables locales, frames de funciones
- **Heap** (crece hacia arriba): `malloc`/`free`
- **Datos estáticos**: variables globales, strings literales

```
0                                                    16 MB
┌──────────┬────────────────────────┬────────────────┐
│  Data    │     Heap (malloc) →    │    ← Stack     │
│ (global) │                        │                │
└──────────┴────────────────────────┴────────────────┘
```

## Cambiar el tamaño de memoria

### Tamaño fijo

```bash
# 64 MB de memoria
emcc programa.c -o programa.html -s TOTAL_MEMORY=67108864

# 256 MB
emcc programa.c -o programa.html -s TOTAL_MEMORY=268435456

# También se puede usar INITIAL_MEMORY (alias moderno)
emcc programa.c -o programa.html -s INITIAL_MEMORY=67108864
```

**Restricción**: el tamaño debe ser múltiplo de 64 KB (65536 bytes = 1 página Wasm).

### Memoria dinámica (crecimiento)

```bash
# Permitir que la memoria crezca según se necesite
emcc programa.c -o programa.html -s ALLOW_MEMORY_GROWTH=1

# Con límite máximo
emcc programa.c -o programa.html \
  -s ALLOW_MEMORY_GROWTH=1 \
  -s MAXIMUM_MEMORY=268435456    # Máximo 256 MB
```

## ALLOW_MEMORY_GROWTH: pros y contras

| Aspecto | Memoria fija | Memoria dinámica |
|---------|-------------|------------------|
| Rendimiento | Ligeramente mejor | Overhead en cada acceso |
| Simplicidad | Debes estimar máximo | Se adapta al uso |
| Fallo por memoria | `malloc` retorna NULL | Crece (hasta el límite) |
| Vistas HEAP | Estables | Se invalidan al crecer |

### El problema de las vistas HEAP

Con `ALLOW_MEMORY_GROWTH=1`, cuando la memoria crece, el `ArrayBuffer` se reemplaza por uno nuevo. Las vistas tipadas (`HEAP32`, `HEAPF32`, etc.) se recrean automáticamente, **pero** si guardaste una referencia vieja, apuntará al buffer antiguo:

```javascript
// PELIGROSO con ALLOW_MEMORY_GROWTH:
const heap = Module.HEAP32;  // Guardar referencia
Module._funcion_que_hace_malloc();  // Puede causar memory growth
heap[0] = 42;  // ¡heap puede apuntar al buffer viejo!

// SEGURO:
Module._funcion_que_hace_malloc();
Module.HEAP32[0] = 42;  // Siempre usar Module.HEAP32 directamente
```

## Tamaño del stack

```bash
# Stack por defecto: 64 KB
# Cambiar a 1 MB:
emcc programa.c -o programa.html -s STACK_SIZE=1048576

# Útil si tienes recursión profunda o arrays grandes en stack
```

## Diagnosticar problemas de memoria

### malloc retorna NULL

```c
int *datos = malloc(1000000 * sizeof(int));  // 4 MB
if (datos == NULL) {
  printf("ERROR: no hay memoria suficiente\n");
  printf("Compila con -s TOTAL_MEMORY= mayor o -s ALLOW_MEMORY_GROWTH=1\n");
  return 1;
}
```

### Stack overflow

Si tienes arrays muy grandes en variables locales:

```c
void funcion() {
  int buffer[1000000];  // 4 MB en stack → STACK OVERFLOW
  // Solución: usar malloc o aumentar STACK_SIZE
}
```

### Ver uso de memoria en JavaScript

```javascript
// Tamaño total de memoria (bytes)
console.log('Memoria total:', Module.HEAP8.length);

// En MB
console.log('Memoria total:', (Module.HEAP8.length / 1024 / 1024).toFixed(1), 'MB');
```

## Recomendaciones

| Caso | Configuración |
|------|---------------|
| Programa simple | Default (16 MB) |
| Procesamiento de datos | `-s INITIAL_MEMORY=67108864` (64 MB) |
| Tamaño variable | `-s ALLOW_MEMORY_GROWTH=1` |
| Juegos/gráficos | `-s INITIAL_MEMORY=134217728` (128 MB) |
| Máxima seguridad | Memoria fija + verificar `malloc` |
