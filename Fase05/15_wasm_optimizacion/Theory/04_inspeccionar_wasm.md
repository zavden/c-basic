# Inspeccionar Archivos .wasm

## ¿Por qué inspeccionar?

Inspeccionar el `.wasm` te permite:
- Ver qué funciones se exportan
- Verificar que dead code elimination funcionó
- Entender el tamaño de cada sección
- Debuggear problemas de interop
- Comparar tamaños entre versiones

## Herramienta 1: wabt (WebAssembly Binary Toolkit)

### Instalación

```bash
# Debian/Ubuntu
sudo apt install wabt

# macOS
brew install wabt
```

### wasm-objdump: inspeccionar secciones

```bash
# Ver resumen de secciones
wasm-objdump -h programa.wasm

# Ejemplo de salida:
# Section Details:
#   Type[5]      ← tipos de funciones
#   Import[3]    ← funciones importadas (del runtime JS)
#   Function[12] ← funciones definidas
#   Table[1]     ← tabla de funciones indirectas
#   Memory[1]    ← definición de memoria
#   Global[3]    ← variables globales
#   Export[5]    ← funciones exportadas (accesibles desde JS)
#   Code[12]     ← bytecode de las funciones
#   Data[2]      ← datos iniciales (strings, globals)
```

### Ver exports

```bash
wasm-objdump -x programa.wasm | grep -A 20 "Export"

# Salida:
# Export[5]:
#  - memory[0] -> "memory"
#  - func[3] -> "main"
#  - func[5] -> "sumar"
#  - func[7] -> "multiplicar"
#  - func[12] -> "malloc"
```

### Ver imports

```bash
wasm-objdump -x programa.wasm | grep -A 20 "Import"

# Salida:
# Import[3]:
#  - func[0] sig=1 <env.emscripten_memcpy_js>
#  - func[1] sig=2 <env.fd_write>
#  - func[2] sig=3 <wasi_snapshot_preview1.proc_exit>
```

### Desensamblar

```bash
# Ver instrucciones Wasm (bytecode)
wasm-objdump -d programa.wasm | head -50

# Buscar una función específica
wasm-objdump -d programa.wasm | grep -A 20 "func\[5\]"
```

## Herramienta 2: wasm2wat (binario → texto)

Convierte el `.wasm` binario a formato WAT (WebAssembly Text), que es legible:

```bash
wasm2wat programa.wasm -o programa.wat
cat programa.wat
```

Ejemplo de WAT:

```wat
(module
  (type (;0;) (func (param i32 i32) (result i32)))
  (func (;5;) (type 0) (param i32 i32) (result i32)
    local.get 0
    local.get 1
    i32.add)
  (export "sumar" (func 5))
)
```

Esto es la función `int sumar(int a, int b) { return a + b; }` en formato texto de Wasm. Se lee:
1. Tomar parámetro 0 (a)
2. Tomar parámetro 1 (b)
3. Sumarlos (`i32.add`)

## Herramienta 3: Chrome DevTools

1. Abrir tu página Wasm en Chrome
2. `F12` → pestaña **Sources**
3. Buscar el archivo `.wasm` en el árbol
4. Chrome muestra el WAT decompilado
5. Puedes poner **breakpoints** en instrucciones Wasm

Con `-g` o `-g4` (source maps), Chrome muestra **el código C original**.

## Herramienta 4: wasm-opt (binaryen)

`wasm-opt` optimiza un `.wasm` ya compilado:

```bash
# Instalar binaryen
sudo apt install binaryen

# Optimizar un .wasm existente
wasm-opt -Os programa.wasm -o programa_opt.wasm

# Comparar
ls -lh programa.wasm programa_opt.wasm
```

Útil si recibes un `.wasm` de terceros y quieres reducir su tamaño.

## Herramienta 5: twiggy (análisis de tamaño)

```bash
# Instalar (requiere Rust/cargo)
cargo install twiggy

# Analizar qué ocupa más espacio
twiggy top programa.wasm

# Ver árbol de dependencias de tamaño
twiggy dominators programa.wasm
```

## Checklist de inspección

1. **`wasm-objdump -x`**: ¿se exportan solo las funciones necesarias?
2. **`ls -lh *.wasm`**: ¿el tamaño es razonable para el programa?
3. **`wasm-objdump -h`**: ¿la sección Data es muy grande? (strings/datos innecesarios)
4. **Chrome DevTools**: ¿el programa funciona correctamente?
5. **`wasm-opt -Os`**: ¿se puede reducir más?
