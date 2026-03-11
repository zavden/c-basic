# Servir WebAssembly Localmente

## ¿Por qué necesito un servidor?

Los archivos `.wasm` **NO se pueden abrir directamente** como `file:///ruta/programa.html`. El navegador bloquea la carga del `.wasm` por políticas de seguridad (CORS y MIME types).

```
❌ file:///home/user/programa.html     → Error: no puede cargar .wasm
✅ http://localhost:8080/programa.html  → Funciona
```

## Opción 1: Python (la más simple)

```bash
# Navegar al directorio con los archivos
cd /ruta/a/mis/archivos/

# Iniciar servidor en puerto 8080
python3 -m http.server 8080

# Abrir en el navegador:
# http://localhost:8080/programa.html
```

Para detener: `Ctrl+C` en la terminal.

## Opción 2: emrun (incluido con Emscripten)

```bash
# Compila y abre automáticamente en el navegador
emrun programa.html

# O especificar puerto
emrun --port 8080 programa.html

# Sin abrir navegador automáticamente
emrun --no_browser --port 8080 programa.html
```

`emrun` es más conveniente porque:
- Abre el navegador automáticamente.
- Configura los MIME types correctos.
- Captura `stdout`/`stderr` y los muestra en la terminal.

## Opción 3: Node.js (si lo tienes instalado)

```bash
npx serve .
# o
npx http-server -p 8080
```

## Ver el output de printf

Cuando tu programa C hace `printf`, el texto aparece en:

1. **Shell de Emscripten** (si usaste `-o programa.html`): en el textarea de la página.
2. **DevTools del navegador**: `F12` → pestaña "Console".
3. **Terminal** (si usas `emrun`): se reenvía stdout a la terminal.

### Abrir DevTools

- **Chrome/Edge**: `F12` o `Ctrl+Shift+I`
- **Firefox**: `F12` o `Ctrl+Shift+I`
- Ir a la pestaña **Console**

## MIME types

El servidor debe enviar el MIME type correcto para `.wasm`:

```
Content-Type: application/wasm
```

Python y emrun lo hacen automáticamente. Si usas otro servidor y ves errores como `Uncaught (in promise) TypeError: Failed to execute 'compile'`, verifica que el MIME type sea correcto.

## Flujo de trabajo recomendado

```bash
# Terminal 1: compilar
emcc programa.c -o programa.html

# Terminal 2: servir (dejar corriendo)
python3 -m http.server 8080

# Navegador: recargar página después de cada recompilación
# F5 o Ctrl+R
```

O todo en uno:

```bash
emcc programa.c -o programa.html && emrun programa.html
```

## Script de conveniencia

```bash
#!/bin/bash
# build_and_serve.sh
set -e
echo "Compilando $1..."
emcc "$1" -o output.html
echo "Sirviendo en http://localhost:8080/output.html"
python3 -m http.server 8080
```

```bash
chmod +x build_and_serve.sh
./build_and_serve.sh mi_programa.c
```
