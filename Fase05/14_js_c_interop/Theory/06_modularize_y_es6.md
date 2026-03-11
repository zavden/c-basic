# MODULARIZE y módulos ES6

## El problema del global Module

Por defecto, Emscripten crea un objeto `Module` global. Esto causa problemas si:
- Tienes múltiples módulos Wasm en la misma página.
- Quieres usar import/export de ES6.
- Necesitas control sobre cuándo se inicializa el módulo.

## MODULARIZE

Con `-s MODULARIZE=1`, Emscripten genera una **función factory** en vez de ejecutar inmediatamente:

```bash
emcc programa.c -o programa.js \
  -s MODULARIZE=1 \
  -s EXPORT_NAME="createMyModule"
```

```javascript
// Sin MODULARIZE (por defecto):
// Module ya existe cuando el script carga
Module.ccall('sumar', 'number', ['number', 'number'], [3, 7]);

// Con MODULARIZE:
// Debes llamar a la factory function
createMyModule().then(function(Module) {
  Module.ccall('sumar', 'number', ['number', 'number'], [3, 7]);
});

// O con async/await:
async function main() {
  const Module = await createMyModule();
  const resultado = Module.ccall('sumar', 'number', ['number', 'number'], [3, 7]);
  console.log(resultado);
}
main();
```

## Pasar opciones al módulo

Con MODULARIZE, puedes pasar configuración:

```javascript
const Module = await createMyModule({
  print: function(text) {
    document.getElementById('output').textContent += text + '\n';
  },
  printErr: function(text) {
    console.error('[WASM]', text);
  },
  onRuntimeInitialized: function() {
    console.log('Módulo listo!');
  }
});
```

## Módulo ES6

Para usar `import`/`export` de módulos ES6:

```bash
emcc programa.c -o programa.mjs \
  -s MODULARIZE=1 \
  -s EXPORT_NAME="createModule" \
  -s EXPORT_ES6=1
```

```javascript
// En tu código ES6:
import createModule from './programa.mjs';

const Module = await createModule();
console.log(Module._sumar(3, 7));
```

**Nota**: el archivo debe tener extensión `.mjs`, o el HTML debe usar `<script type="module">`.

```html
<script type="module">
  import createModule from './programa.mjs';

  const Module = await createModule();
  const resultado = Module._sumar(3, 7);
  document.getElementById('result').textContent = resultado;
</script>
```

## Múltiples módulos en una página

Con MODULARIZE, puedes tener varios módulos Wasm independientes:

```javascript
import createMath from './math.mjs';
import createCrypto from './crypto.mjs';

const mathModule = await createMath();
const cryptoModule = await createCrypto();

// Cada módulo tiene su propia memoria y funciones
const suma = mathModule._sumar(3, 7);
const hash = cryptoModule._hash("hola");
```

## Integración con frameworks web

### Con un HTML simple

```html
<!DOCTYPE html>
<html>
<head><title>Wasm Module</title></head>
<body>
  <div id="output"></div>
  <button id="btn">Calcular</button>

  <script type="module">
    import createModule from './lib.mjs';

    const Module = await createModule({
      print: (text) => {
        document.getElementById('output').textContent += text + '\n';
      }
    });

    document.getElementById('btn').addEventListener('click', () => {
      const resultado = Module.ccall('calcular', 'number', ['number'], [42]);
      alert(`Resultado: ${resultado}`);
    });
  </script>
</body>
</html>
```

## Resumen de flags

```bash
# Módulo básico (global Module)
emcc lib.c -o lib.js

# Módulo factory (MODULARIZE)
emcc lib.c -o lib.js -s MODULARIZE=1 -s EXPORT_NAME="createLib"

# Módulo ES6
emcc lib.c -o lib.mjs -s MODULARIZE=1 -s EXPORT_NAME="createLib" -s EXPORT_ES6=1

# Flags adicionales comunes
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"
-s NO_EXIT_RUNTIME=1
-s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_mi_funcion']"
```

## Cuándo usar cada modo

| Modo | Cuándo |
|------|--------|
| Default (global Module) | Prototipos rápidos, un solo módulo |
| MODULARIZE | Producción, múltiples módulos, control de inicialización |
| MODULARIZE + ES6 | Integración con frameworks modernos (React, Vue, Svelte) |
