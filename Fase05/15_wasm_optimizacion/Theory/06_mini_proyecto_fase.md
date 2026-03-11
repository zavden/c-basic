# Mini-Proyecto de Fase: C en el Navegador

## Objetivo

Tomar un programa C de las Fases anteriores (2-4) y convertirlo en una **aplicación web funcional** usando todo lo aprendido en la Fase 5:

1. **Módulo 13**: Compilar con `emcc`, servir localmente
2. **Módulo 14**: Exportar funciones, interop JS↔C, UI web
3. **Módulo 15**: Optimizar tamaño, inspeccionar artefactos

## Ideas de proyecto

### Opción A: Calculadora de Geometría 2D
Usar los structs `Punto` y `Vec2` de la Fase 3:
- Inputs para coordenadas
- Calcular distancias, áreas, perímetros
- Visualizar puntos en un `<canvas>`
- Lógica en C, renderizado en JS

### Opción B: Analizador de Texto
Usar funciones de `string.h` de la Fase 2:
- Textarea para ingresar texto
- Contar palabras, caracteres, líneas
- Frecuencia de caracteres (histograma)
- Buscar patrones
- Procesamiento en C, UI en JS

### Opción C: Simulador de Partículas
Usar structs y arrays dinámicos de la Fase 3:
- Sistema de partículas con posición/velocidad
- Actualizar posiciones en C (loop de simulación)
- Dibujar en `<canvas>` desde JS
- Controles: añadir partículas, cambiar gravedad

### Opción D: Programa propio
Cualquier programa de las Fases 2-4 portado a la web.

## Estructura recomendada

```
mini_proyecto/
├── src/
│   └── logica.c         ← Toda la lógica en C
├── web/
│   ├── index.html        ← UI
│   ├── app.js            ← JavaScript que usa el módulo Wasm
│   └── style.css         ← Estilos
├── Makefile              ← Build con emcc
└── README.md             ← Documentación
```

## Makefile del mini-proyecto

```makefile
EMCC = emcc
EMFLAGS = -Os --closure 1
EXPORTS = -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"
FUNCTIONS = -s EXPORTED_FUNCTIONS="['_main','_malloc','_free']"
# Añadir tus funciones a FUNCTIONS

all: build

build:
	$(EMCC) $(EMFLAGS) $(EXPORTS) $(FUNCTIONS) \
		-s NO_EXIT_RUNTIME=1 \
		-s MODULARIZE=1 \
		-s EXPORT_NAME="createApp" \
		src/logica.c -o web/app_wasm.js -lm

serve: build
	cd web && python3 -m http.server 8080

clean:
	rm -f web/app_wasm.js web/app_wasm.wasm

.PHONY: all build serve clean
```

## Checklist de entrega

### Funcionalidad
- [ ] El programa compila sin warnings con `emcc -Wall`
- [ ] La aplicación funciona en el navegador
- [ ] La lógica está en C (no en JavaScript)
- [ ] La UI es usable (inputs, botones, output visible)

### Interop
- [ ] Al menos 3 funciones C exportadas
- [ ] Al menos 1 uso de datos compartidos (HEAP o _malloc)
- [ ] JavaScript llama a C y muestra resultados

### Optimización
- [ ] Compilado con `-Os` o `-O2`
- [ ] Tamaño del `.wasm` verificado con `ls -lh`
- [ ] `wasm-objdump -x` muestra solo los exports necesarios

### Calidad
- [ ] `README.md` con instrucciones de build y uso
- [ ] Código C con comentarios explicativos
- [ ] Sin memory leaks (todo `_malloc` tiene su `_free`)

## Flujo de trabajo

```bash
# 1. Escribir la lógica en C, probar con gcc
gcc -Wall -std=c11 src/logica.c -o test_nativo -lm
./test_nativo

# 2. Compilar a Wasm
make build

# 3. Crear la UI (HTML + JS)
# Editar web/index.html y web/app.js

# 4. Servir y probar
make serve
# → http://localhost:8080

# 5. Inspeccionar
wasm-objdump -x web/app_wasm.wasm
ls -lh web/app_wasm.wasm web/app_wasm.js

# 6. Optimizar si es necesario
# Ajustar flags en Makefile

# 7. Documentar en README.md
```
