# 🗺️ Roadmap: De C Básico a WebAssembly y WebGPU

> **Tu perfil**: Python (intermedio) · Linux Debian (básico) · C (novato) · Meta: WebAssembly + WebGPU

C es el lenguaje que expone **cómo funciona realmente la computadora**: la memoria RAM, los punteros, los registros. Python te escondía todo eso (con el recolector de basura, el tipado dinámico, el intérprete). Aquí irás "bajando el capó". Todo lo que aprendas aquí será la base directa para entender cómo funciona WebAssembly por dentro, y para manejar las APIs de WebGPU que usan `structs`, `descriptors` y gestión manual de buffers.

**Duración estimada total**: 4 a 6 meses a ritmo de 1-2 horas diarias.
**Herramientas centrales**: GCC, Make/CMake, Emscripten, `wgpu-native`.
**Directorio base**: `/Users/debora/LEARNING/CBasic/`

### Prerrequisitos verificables antes de comenzar

Antes de iniciar el primer módulo, asegúrate de tener esto funcional en tu Debian:

```bash
# Verificar o instalar herramientas esenciales
sudo apt update && sudo apt install -y gcc gdb make valgrind git cmake
gcc --version    # Debería mostrar gcc 10+ (Debian 11) o gcc 12+ (Debian 12)
```

---

## 📌 Tabla de Contenidos

| # | Fase | Módulos | Duración est. |
|---|------|---------|--------------|
| 1 | [Cimientos de C y Entorno Debian](#fase-1) | `01` – `03` | 3 semanas |
| 2 | [Memoria, Punteros y Arrays](#fase-2) | `04` – `07` | 4 semanas |
| 3 | [Structs, I/O y Build Systems](#fase-3) | `08` – `10` | 3 semanas |
| 4 | [Depuración y Herramientas Profesionales](#fase-4) | `11` – `12` | 2 semanas |
| 5 | [WebAssembly con Emscripten](#fase-5) | `13` – `15` | 3 semanas |
| 6 | [WebGPU con wgpu-native](#fase-6) | `16` – `20` | 4 semanas |
| 7 | [Proyecto Integrador Final](#fase-7) | `21` | 3 semanas |

---

<a name="fase-1"></a>
## 🛠️ Fase 1: Cimientos de C y Entorno Debian
*Duración estimada: 3 semanas*
*Objetivo: Sentirte cómodo compilando, organizando proyectos y entendiendo la sintaxis básica de C comparada con Python.*

### `01_hello_linux/` — El Entorno de Trabajo
- Comandos esenciales de terminal: `ls -la`, `cd`, `mkdir -p`, `rm`, `cp`, `mv`, `cat`, `less`, `man`.
- Redirección y pipes: `>`, `>>`, `|`, `2>&1`. Ejemplo: `gcc main.c 2>&1 | less`.
- Herramienta `apt` para instalar paquetes: `gcc`, `gdb`, `make`, `valgrind`, `git`.
- Uso de un editor de texto en terminal: `nano` (sencillo) o `vim` (avanzado). Uso de VS Code con la terminal integrada.
- Escribir, compilar y ejecutar `hola_mundo.c` con **GCC**.
- El ciclo de vida completo de un programa en C:
  ```
  .c → Preprocesador (#include, #define) → Compilación (.s) → Ensamblado (.o) → Enlace (link) → Ejecutable
  ```
- Flags útiles del compilador:
  | Flag | Propósito |
  |------|-----------|
  | `-Wall -Wextra` | Activar todos los warnings (siempre usarlos) |
  | `-std=c11` | Usar el estándar C11 (moderno y portable) |
  | `-o nombre` | Nombrar el ejecutable de salida |
  | `-g` | Incluir info de depuración para GDB |
  | `-E` | Solo preprocesar (ver qué hace `#include`) |
  | `-S` | Generar ensamblador (ver qué genera el compilador) |
- **Comparación Python↔C**: `python3 script.py` interpreta línea a línea; `gcc -o prog main.c && ./prog` compila todo primero y luego ejecuta. Si hay un error de sintaxis en la línea 200, Python llega a ella cuando la ejecuta, C lo detecta **antes** de ejecutar nada.

### `02_tipos_y_variables/` — Sistema de Tipos Estático
- Tipos primitivos: `int`, `long`, `float`, `double`, `char`, `_Bool`.
- **Tipado estático**: debes declarar el tipo antes de usar la variable (lo opuesto a Python).
- Tamaños en memoria: `sizeof(int)` — cada tipo ocupa un número fijo de bytes. No todos los `int` tienen el mismo tamaño en todas las plataformas.
- Uso de `<stdint.h>`: `uint8_t`, `int32_t`, `uint64_t` — tipos con tamaño **garantizado**, **críticos** en WebAssembly y buffers de GPU.
- Operadores aritméticos (`+`, `-`, `*`, `/`, `%`) y lógicos (`&&`, `||`, `!`).
- Operadores bit a bit (`&`, `|`, `^`, `~`, `<<`, `>>`) — parece exótico, pero se usan constantemente en flags de WebGPU.
  ```c
  // Ejemplo real de WebGPU: combinar flags con operadores bit a bit
  WGPUBufferUsage usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
  ```
- Constantes con `#define` (preprocesador, sin tipo) vs. `const` (con tipo, más seguro).
- `printf` y `scanf`: entrada/salida formateada.
  | Especificador | Tipo | Ejemplo |
  |---------------|------|---------|
  | `%d` | `int` | `printf("%d", 42)` |
  | `%f` | `float/double` | `printf("%.2f", 3.14)` |
  | `%s` | `char*` (string) | `printf("%s", "hola")` |
  | `%p` | puntero (dirección) | `printf("%p", &x)` |
  | `%zu` | `size_t` | `printf("%zu", sizeof(int))` |
  | `%u` | `unsigned int` | `printf("%u", 255u)` |
- **Comparación Python↔C**: en Python `x = 42` y luego `x = "hola"` es legal. En C, una vez declarado `int x = 42;`, tratar de asignar `x = "hola"` es un **error de compilación**.

### `03_control_de_flujo/` — Condicionales, Bucles y Funciones
- `if / else if / else`, operador ternario `condition ? a : b`.
- Bucles: `for`, `while`, `do-while`. `break` y `continue`.
- `switch / case` (el equivalente del `match` de Python 3.10+ pero más limitado y más rápido). No olvidar `break` en cada `case`.
- **El Preprocesador en detalle**: `#include`, `#define`, `#ifdef / #ifndef / #endif`, macros con parámetros.
  - Los *include guards* en archivos `.h`:
    ```c
    #ifndef MI_HEADER_H
    #define MI_HEADER_H
    // declaraciones...
    #endif
    ```
- Funciones: declaración vs. definición, prototipos, valor de retorno, `void`.
- El concepto de **paso por valor**: las funciones reciben *copias* de los argumentos (esto cambiará radicalmente cuando veamos punteros).
- **Compilación multi-archivo**: separar código en `main.c`, `utils.c`, `utils.h`. Compilar con `gcc main.c utils.c -o programa`.
- Makefile básico con reglas de compilación automáticas.
- **Comparación Python↔C**: en Python puedes definir funciones en cualquier orden. En C debes *declarar* (prototipo) antes de usar; *definir* puede ser después.

---

<a name="fase-2"></a>
## 🧠 Fase 2: El Corazón de C — Memoria y Punteros
*Duración estimada: 4 semanas (la fase más importante de todo el roadmap)*
*Objetivo: Dominar lo que Python ocultaba. Sin esto, WebAssembly y WebGPU no tendrán sentido.*

### `04_punteros_basicos/` — Direcciones y Desreferencias
- ¿Qué es la memoria RAM? Modelo mental de celdas con direcciones hexadecimales.
  ```
  Dirección   │ Valor
  ────────────┼──────
  0x7fff0010  │  42       ← int x = 42;
  0x7fff0018  │  0x7fff0010  ← int *ptr = &x;
  ```
- Operadores `&` (obtener la dirección de una variable) y `*` (leer/escribir el valor en esa dirección).
- Tipos de punteros: `int*`, `char*`, `float*`, `void*` (el puntero genérico).
- Paso por referencia: modificar variables desde dentro de una función usando punteros.
  ```c
  // En Python: las listas se pasan "por referencia" automáticamente.
  // En C: debes usar punteros explícitamente para modificar algo fuera de la función.
  void duplicar(int *n) { *n = *n * 2; }
  ```
- Punteros nulos: `NULL`, y por qué *nunca* se debe desreferenciar un puntero nulo.
- **Errores comunes**: desreferenciar punteros no inicializados, confundir `*` y `&`, olvidar el `*` al desreferenciar.

### `05_arrays_y_punteros/` — La Identidad Array ≈ Puntero
- Arrays estáticos: cómo se almacenan contiguamente en memoria.
- La equivalencia fundamental: el nombre de un array *decae* a un puntero a su primer elemento.
- Aritmética de punteros: `ptr + 1`, `ptr++`, relación `*(ptr + i)` ↔ `ptr[i]` (son equivalentes).
- Pasar arrays a funciones: se pasa un puntero al primer elemento, NO una copia (a diferencia de simples `int`).
- Arrays multidimensionales y representación en memoria lineal (row-major) — cómo GPU y Wasm ven los datos en memoria.
- Punteros a funciones: concepto básico y usos (callbacks), muy utilizado en APIs como WebGPU para manejar eventos asíncronos.
  ```c
  // Un callback: función que se pasa como argumento a otra función
  void on_ready(WGPUDevice device) { printf("¡GPU lista!\n"); }
  wgpuAdapterRequestDevice(adapter, &descriptor, on_ready, NULL);
  ```

### `06_strings_en_c/` — Cadenas de Caracteres
- Un string es simplemente un `char[]` terminado en el carácter nulo `'\0'`.
  ```c
  char msg[] = "hola";  // En memoria: {'h','o','l','a','\0'} → 5 bytes
  ```
- Funciones de `<string.h>` y cuándo usar cada una:
  | Función | Propósito | ¿Segura? |
  |---------|-----------|----------|
  | `strlen(s)` | Longitud (sin contar `\0`) | ✅ |
  | `strcmp(a, b)` | Comparar dos strings | ✅ |
  | `strcpy(dst, src)` | Copiar | ⚠️ sin límite |
  | `strncpy(dst, src, n)` | Copiar con límite | ✅ |
  | `snprintf(dst, n, fmt, ...)` | Formato seguro | ✅ |
  | `sprintf(dst, fmt, ...)` | Formato sin límite | ❌ |
- Peligros clásicos: desbordamiento de buffer (*buffer overflow*), la vulnerabilidad de seguridad más famosa de la historia de la computación.
- Strings literales (`"hola"`) son constantes en memoria de solo lectura. `char msg[]` es una copia mutable.
- **Comparación Python↔C**: `"hola" + " mundo"` en Python es trivial. En C necesitas `snprintf` o `strcat` y espacio suficiente preasignado.

### `07_heap_y_memoria_dinamica/` — malloc, calloc, free
- El modelo de dos memorias:
  | | Stack | Heap |
  |---|-------|------|
  | **Control** | Automático (el compilador) | Manual (tú con `malloc`/`free`) |
  | **Velocidad** | Muy rápida | Más lenta |
  | **Tamaño** | Limitado (~1-8 MB) | Grande (hasta la RAM disponible) |
  | **Duración** | Hasta que la función retorna | Hasta que llames `free()` |
  | **Uso típico** | Variables locales | Arrays de tamaño variable, datos persistentes |
- `malloc(n)`: reservar `n` bytes sin inicializar. **Siempre verificar** que no devuelva `NULL`.
- `calloc(count, size)`: reservar e inicializar a cero — preferible cuando necesitas ceros.
- `realloc(ptr, new_size)`: redimensionar un bloque ya asignado.
- `free(ptr)`: liberar la memoria. La regla de oro: **cada `malloc` necesita exactamente un `free`**.
- Errores clásicos y sus consecuencias:
  | Error | Consecuencia |
  |-------|-------------|
  | *memory leak* | El programa consume RAM infinitamente |
  | *use-after-free* | Leer datos corruptos o crashear |
  | *double-free* | Corrupción del heap, crash impredecible |
  | *buffer overflow* | Sobreescribir data ajena, vulnerabilidad de seguridad |
- **Patrón idiomático** que usaremos siempre:
  ```c
  int *datos = malloc(100 * sizeof(int));
  if (datos == NULL) { fprintf(stderr, "Error: sin memoria\n"); exit(1); }
  // ... usar datos ...
  free(datos);
  datos = NULL;  // Buena práctica: prevenir use-after-free
  ```
- **Comparación Python↔C**: `lista = [0] * 100` en Python → `int *arr = calloc(100, sizeof(int))` en C. Python libera automáticamente; en C si olvidas `free`, es un *leak*.

---

<a name="fase-3"></a>
## 🏗️ Fase 3: Structs, Entrada/Salida y Build Systems
*Duración estimada: 3 semanas*
*Objetivo: Organizar datos complejos y modernizar el flujo de compilación. Base directa para las APIs de WebGPU.*

### `08_structs_y_enums/` — Estructuras de Datos
- `struct`: agrupar variables relacionadas bajo un mismo nombre (similar a una `dataclass` de Python sin métodos).
- `typedef struct`: crear alias para no escribir `struct` en cada declaración.
- `enum`: conjunto de constantes nombradas, útiles para estados y tipos.
  ```c
  typedef enum { ESTADO_IDLE, ESTADO_CORRIENDO, ESTADO_ERROR } Estado;
  ```
- **Punteros a structs** y el operador `->` (equivale a `(*ptr).campo`). Patrón fundamental en toda API de gráficos.
- Structs anidadas: `structs` que contienen otros `structs` — el patrón exacto de los **descriptors** de WebGPU:
  ```c
  // Así se ve el código real de WebGPU en C — puro structs anidados
  WGPURenderPipelineDescriptor pipelineDesc = {
      .vertex = {
          .module = shaderModule,
          .entryPoint = "vs_main",
          .bufferCount = 1,
          .buffers = &vertexBufferLayout,
      },
      .fragment = &fragmentState,
      .primitive = { .topology = WGPUPrimitiveTopology_TriangleList },
  };
  ```
- **Designated initializers** (`.campo = valor`): Inicialización nombrada de structs — sintaxis de C99 que WebGPU usa extensivamente.
- Hacer un "mini-proyecto" que modele datos reales con structs: un inventario, una lista de puntos 2D, etc.
- **Comparación Python↔C**: similar a un `dict` o `@dataclass` de Python, pero de tamaño fijo en memoria, sin métodos y sin herencia.

### `09_file_io/` — Entrada y Salida de Archivos
- `fopen()`, `fclose()`, `fread()`, `fwrite()`, `fprintf()`, `fscanf()`, `fgets()`.
- Diferencia entre modo texto y modo binario (`"r"`, `"w"`, `"rb"`, `"wb"`).
- Siempre verificar que `fopen` no retorne `NULL` (archivo no encontrado, permisos, etc.).
- Lectura de archivos de configuración simples.
- Leer un archivo completo a un buffer en memoria: patrón `fseek` + `ftell` + `malloc` + `fread`.
  > Este patrón exacto lo usaremos después para leer archivos `.wgsl` (shaders) desde disco.
- **Ejercicio práctico**: leer un archivo de texto línea por línea y contar palabras/líneas (mini-`wc`).

### `10_cmake_y_proyectos/` — Build Systems Profesionales
- Por qué un solo `gcc main.c utils.c` no escala: recompilación innecesaria, dependencias, librerías externas.
- **Makefile** avanzado: variables, patrones (`%.o: %.c`), reglas automáticas, `clean`.
- Introducción a **CMake**: el estándar de la industria en C/C++ moderno.
  - `CMakeLists.txt` básico: `cmake_minimum_required`, `project`, `add_executable`.
  - Estructura de proyecto profesional:
    ```
    mi_proyecto/
    ├── CMakeLists.txt
    ├── src/
    │   ├── main.c
    │   └── utils.c
    ├── include/
    │   └── utils.h
    └── build/          ← generado, nunca se sube a git
    ```
  - Comandos: `cmake -B build`, `cmake --build build`, `./build/mi_programa`.
  - Enlazar librerías externas con `find_package` y `target_link_libraries`.
- Scripts de Bash en Debian para automatización:
  - `build.sh`: limpiar + configurar + compilar.
  - `run.sh`: compilar y ejecutar. Pasar argumentos de línea de comandos.
  - Permisos de ejecución: `chmod +x script.sh`.
- Introducción a **Git** básico: `init`, `add`, `commit`, `log`, `diff`, `.gitignore` (ignorar `build/`).

---

<a name="fase-4"></a>
## 🔍 Fase 4: Depuración y Herramientas Profesionales
*Duración estimada: 2 semanas*
*Objetivo: Aprender a encontrar y corregir bugs. Habilidad crítica que te ahorrará horas de frustración en las fases siguientes.*

### `11_gdb_debugger/` — El Depurador de GNU
- Compilar con `-g` para incluir información de depuración.
- Comandos esenciales de GDB:
  | Comando | Acción |
  |---------|--------|
  | `break main` | Punto de parada en la función `main` |
  | `break archivo.c:42` | Punto de parada en la línea 42 |
  | `run` | Iniciar ejecución |
  | `next` | Ejecutar una línea (sin entrar en funciones) |
  | `step` | Ejecutar una línea (entrando en funciones) |
  | `print variable` | Ver el valor de una variable |
  | `print *ptr` | Ver el valor al que apunta un puntero |
  | `backtrace` | Ver la pila de llamadas (¿cómo llegué aquí?) |
  | `continue` | Continuar hasta el siguiente breakpoint |
  | `quit` | Salir de GDB |
- Encontrar la causa raíz de un *segmentation fault* (el crash más común en C): GDB te dice **exactamente** en qué línea ocurrió.
- **Ejercicio práctico**: depurar intencionalmente un programa con bugs (puntero nulo, acceso fuera de array, etc.).

### `12_valgrind_y_sanitizers/` — Detección de Errores de Memoria
- **Valgrind / Memcheck**: detectar *memory leaks*, accesos inválidos, variables sin inicializar.
  ```bash
  valgrind --leak-check=full --show-leak-kinds=all ./mi_programa
  ```
  - Interpretar la salida: "definitely lost", "indirectly lost", "still reachable".
- **AddressSanitizer (ASan)**: flag de GCC/Clang para detección ultrarrápida. No necesita instalar nada extra.
  ```bash
  gcc -fsanitize=address -g mi.c -o mi_programa && ./mi_programa
  ```
- **UBSan** (Undefined Behavior Sanitizer): detectar comportamientos indefinidos que "funcionan" en tu máquina pero fallarán en otra.
  ```bash
  gcc -fsanitize=undefined -g mi.c -o mi_programa
  ```
- Flujo de trabajo real para todo el resto del curso:
  ```
  Escribir → Compilar con -Wall -Wextra → Ejecutar con Valgrind → Corregir → Repetir
  ```

---

<a name="fase-5"></a>
## 🌐 Fase 5: El Puente a la Web — WebAssembly con Emscripten
*Duración estimada: 3 semanas*
*Objetivo: Tomar el código C ya dominado y ejecutarlo en el navegador web.*

### `13_hello_wasm/` — Emscripten Toolkit
- ¿Qué es WebAssembly? Un formato binario de bajo nivel que todos los navegadores modernos ejecutan a velocidad casi nativa.
- Relación entre tu código C y Wasm: `emcc` compila C → (LLVM IR) → `.wasm` bytecode.
- Instalación y configuración de **Emscripten SDK** (`emsdk`) en Debian:
  ```bash
  git clone https://github.com/emscripten-core/emsdk.git
  cd emsdk && ./emsdk install latest && ./emsdk activate latest
  source ./emsdk_env.sh
  ```
- Compilar C a la web: `emcc hola.c -o hola.html` genera 3 archivos: `.html` + `.js` (glue code) + `.wasm`.
- Diferencias clave entre `emcc` y `gcc`: sandbox de seguridad, sin acceso a archivos del sistema, tamaño del binario.
- Servir localmente (los `.wasm` NO se pueden abrir como archivo local):
  ```bash
  python3 -m http.server 8080   # abrir http://localhost:8080/hola.html
  ```

### `14_js_c_interop/` — C habla con JavaScript
- Exportar funciones C al mundo JavaScript:
  ```c
  #include <emscripten.h>
  EMSCRIPTEN_KEEPALIVE int sumar(int a, int b) { return a + b; }
  ```
  ```javascript
  // Desde JavaScript:
  const resultado = Module.ccall('sumar', 'number', ['number', 'number'], [3, 7]);
  ```
- `Module.cwrap()` vs `Module.ccall()`: wrapper persistente vs llamada única.
- `EM_JS` y `EM_ASM`: ejecutar código JavaScript directamente desde C.
- Acceso a la **memoria lineal** de Wasm desde JavaScript usando `HEAP8`, `HEAP32`, `HEAPF32` — esto es la conexión directa con los punteros que aprendiste en la Fase 2.
- Pasar arrays/buffers entre C y JS: `Module._malloc()`, escribir datos, llamar función C, leer resultado, `Module._free()`.
- Compilar como módulo ES6: `emcc -o lib.js -s MODULARIZE -s EXPORT_NAME=createModule`.

### `15_wasm_optimizacion/` — Wasm en Producción
- Flags de optimización y cuándo usar cada uno:
  | Flag | Efecto | Cuándo usar |
  |------|--------|-------------|
  | `-O0` | Sin optimizar (debug) | Desarrollo |
  | `-O2` | Optimización balanceada | Producción general |
  | `-O3` | Optimización máxima | Cuando la velocidad es crítica |
  | `-Os` | Optimizar tamaño | Cuando el ancho de banda importa |
  | `-Oz` | Tamaño mínimo absoluto | Móviles, conexiones lentas |
- `--closure 1` para minificar el glue code de JavaScript.
- `emcc -s TOTAL_MEMORY=...` y `-s ALLOW_MEMORY_GROWTH=1`: controlar la memoria disponible.
- Inspeccionar archivos `.wasm`: Chrome DevTools > Sources > archivo `.wasm`, o `wasm-objdump -d archivo.wasm`.
- Concepto de **WASI** (WebAssembly System Interface): ejecutar Wasm fuera del navegador con acceso controlado al sistema.
- **Mini-proyecto de la fase**: tomar uno de los ejercicios de las fases 2-3 (por ejemplo, el de structs con puntos 2D) y compilarlo con Emscripten para verlo funcionar en el navegador.

---

<a name="fase-6"></a>
## 🔺 Fase 6: GPU Programming — WebGPU con wgpu-native
*Duración estimada: 4 semanas*
*Objetivo: Escribir código C que habla directamente con la GPU, primero de forma nativa y luego en el navegador.*

### `16_wgpu_setup/` — Instalación y Contexto
- ¿Qué es WebGPU? La nueva API de gráficos moderna multiplataforma (sucesor de WebGL). Disponible en navegador y nativamente.
- Comparación de APIs de gráficos:
  | API | Nivel | Plataformas | Complejidad |
  |-----|-------|-------------|-------------|
  | OpenGL | Alto | Todas (legacy) | Baja |
  | WebGL | Alto | Navegador | Baja |
  | Vulkan | Muy bajo | Desktop/Android | Muy alta |
  | Metal | Bajo | Apple | Media |
  | **WebGPU** | **Medio** | **Todas + navegador** | **Media** |
- Instalar **wgpu-native**: `libwgpu` o binarios precompilados. Enlazar con CMake. Configurar `webgpu.h` y `wgpu.h`.
- Modelo mental del pipeline de inicialización:
  ```
  Instance → requestAdapter → Adapter → requestDevice → Device → getQueue → Queue
  ```
- Entender las cabeceras de C expuestas: tipos opacos (`WGPUDevice`, `WGPUBuffer`), descriptors (structs de configuración), callbacks (punteros a funciones).
- **Patrón asíncrono en C**: WebGPU usa callbacks para operaciones como `requestAdapter`. Esto conecta directamente con los punteros a funciones que aprendimos en `05_arrays_y_punteros/`.

### `17_wgpu_superficie_y_swapchain/` — Ventana y Presentación
- Crear una ventana nativa en Debian con **GLFW** (librería de ventanas multiplataforma en C):
  ```bash
  sudo apt install libglfw3-dev
  ```
- Conectar GLFW con wgpu-native para obtener una `WGPUSurface`.
- Configurar el `WGPUSurfaceConfiguration` (formato de textura, modo de presentación, tamaño).
- Render loop (bucle principal): el concepto de "frame" — cada iteración produce una imagen en pantalla.
- Render básico: limpiar la pantalla con un color sólido (el "Hola Mundo" de los gráficos).
- **Comparación Python↔C**: en bibliotecas como Pygame/Pyglet, todo esto ocurre en 3 líneas. Aquí lo haces manualmente para entender cada paso.

### `18_wgpu_triangle/` — El Triángulo Fundamental
- ¿Por qué un triángulo? Toda la geometría de videojuegos y gráficos 3D se reduce a triángulos.
- **Vertex Buffer (VBO)**: subir un array de vértices desde la RAM (CPU) a la VRAM (GPU) usando `wgpuDeviceCreateBuffer`.
- Descriptores de buffers: `WGPUBufferDescriptor` — el patrón struct-descriptor de WebGPU visto en `08_structs_y_enums/`.
- **Introducción a WGSL** (WebGPU Shading Language):
  - Es un lenguaje independiente que se ejecuta **dentro de la GPU**, no en la CPU.
  - Vertex Shader: posiciona cada vértice en la pantalla.
  - Fragment Shader: colorea cada píxel del triángulo.
  ```wgsl
  // Vertex Shader mínimo en WGSL
  @vertex fn vs_main(@location(0) pos: vec2f) -> @builtin(position) vec4f {
      return vec4f(pos, 0.0, 1.0);
  }
  // Fragment Shader mínimo en WGSL
  @fragment fn fs_main() -> @location(0) vec4f {
      return vec4f(1.0, 0.5, 0.2, 1.0); // Color naranja
  }
  ```
- Cargar el archivo `.wgsl` desde disco usando el patrón de lectura de archivos de `09_file_io/`.
- Configurar el `WGPURenderPipeline`: vertex layout, fragment stage, color targets, primitive topology.
- El bucle de render completo: `CommandEncoder` → `RenderPassEncoder` → `draw` → `submit` → `present`.

### `19_wgpu_uniforms_y_texturas/` — Datos Dinámicos en la GPU
- **Uniform Buffers**: pasar datos que cambian cada frame (matrices de transformación, tiempo, resolución de pantalla).
- **BindGroup y BindGroupLayout**: el sistema de WebGPU para conectar recursos CPU → GPU.
  ```
  CPU (C)                    GPU (WGSL)
  ───────────────────────    ──────────────────
  Uniform Buffer      ──→   @group(0) @binding(0) var<uniform> datos: MiStruct;
  Texture + Sampler   ──→   @group(0) @binding(1) var textura: texture_2d<f32>;
  ```
- Texturas: `WGPUTexture`, `WGPUTextureView`, `WGPUSampler`. Cargar una imagen PNG desde C (usando `stb_image.h`, librería single-header).
- Matrices 4×4 en C: álgebra lineal básica para transformaciones (traslación, rotación, escala).
  - Implementar manualmente `mat4_identity`, `mat4_rotate`, `mat4_multiply` usando arrays `float[16]`.

### `20_wgpu_compute/` — GPGPU y Compute Shaders
- ¿Qué es GPGPU? Usar los miles de núcleos de la GPU para cálculos masivamente paralelos (no solo gráficos).
- `WGPUComputePipeline` y `ComputePassEncoder` — estructura similar al Render Pipeline pero sin gráficos.
- Caso práctico: ejecutar una operación sobre un array de un millón de floats en la GPU y medir la diferencia de tiempo vs. CPU.
- Leer resultados de vuelta a la CPU con `wgpuBufferMapAsync` + callback.
- **Integración con Emscripten**: el mismo código C de WebGPU, compilado con `emcc`, corre en el navegador usando la API WebGPU de JavaScript que Chrome expone. El código C es el mismo; solo cambia el build system.

---

<a name="fase-7"></a>
## 🚀 Fase 7: Proyecto Integrador Final
*Duración estimada: 3 semanas*
*Objetivo: Consolidar TODO lo aprendido en un proyecto real, funcional y publicable.*

### `21_proyecto_final/` — De C a la Web con GPU
Opciones de proyecto (elegiremos el que más te motive):

| Opción | Descripción | Conceptos que refuerza |
|--------|-------------|----------------------|
| **A — Simulador de Partículas** | Miles de partículas calculadas por Compute Shaders, renderizadas en el navegador | Compute + Render + Wasm |
| **B — Visualizador Matemático** | Evalúa `f(x,y)` en la GPU y visualiza como malla 3D coloreada | Uniforms + vertex generation + matrices |
| **C — Ray Marching** | Shader de ray marching estilo Shadertoy, compilado a Wasm | Fragment shaders avanzados + matemáticas |

El proyecto deberá incluir:
- Código C organizado con CMake (`src/`, `include/`, `shaders/`).
- Dual-target: compilado con GCC para escritorio Y con Emscripten para navegador.
- Shaders WGSL propios, cargados desde archivos `.wgsl`.
- Un `README.md` documentando la arquitectura y cómo compilar/ejecutar.

---

## 🗂️ Árbol de Directorios Final Esperado

```
CBasic/
├── ROADMAP.md                        ← este archivo
│
├── 01_hello_linux/                   ─┐
├── 02_tipos_y_variables/              │ Fase 1: Cimientos
├── 03_control_de_flujo/              ─┘
│
├── 04_punteros_basicos/              ─┐
├── 05_arrays_y_punteros/              │ Fase 2: Memoria
├── 06_strings_en_c/                   │
├── 07_heap_y_memoria_dinamica/       ─┘
│
├── 08_structs_y_enums/               ─┐
├── 09_file_io/                        │ Fase 3: Datos complejos
├── 10_cmake_y_proyectos/             ─┘
│
├── 11_gdb_debugger/                  ─┐
├── 12_valgrind_y_sanitizers/         ─┘ Fase 4: Depuración
│
├── 13_hello_wasm/                    ─┐
├── 14_js_c_interop/                   │ Fase 5: WebAssembly
├── 15_wasm_optimizacion/             ─┘
│
├── 16_wgpu_setup/                    ─┐
├── 17_wgpu_superficie_y_swapchain/    │
├── 18_wgpu_triangle/                  │ Fase 6: WebGPU
├── 19_wgpu_uniforms_y_texturas/       │
├── 20_wgpu_compute/                  ─┘
│
└── 21_proyecto_final/                ── Fase 7: Integración
```

---

## 📚 Recursos de Referencia

| Recurso | Tipo | Para qué sirve |
|---------|------|----------------|
| [cppreference.com/c](https://en.cppreference.com/w/c) | Web | Referencia completa del lenguaje C |
| [Beej's Guide to C](https://beej.us/guide/bgc/) | Libro online gratis | Guía práctica de C, excelente para aprender |
| [The C Programming Language (K&R)](https://en.wikipedia.org/wiki/The_C_Programming_Language) | Libro clásico | El libro definitivo de C |
| [Modern C (Jens Gustedt)](https://gustedt.gitlabpages.inria.fr/modern-c/) | Libro online gratis | C moderno (C11/C17), enfoque actualizado |
| [Emscripten Docs](https://emscripten.org/docs/) | Web oficial | Referencia completa de Emscripten |
| [WebGPU Spec (W3C)](https://www.w3.org/TR/webgpu/) | Especificación | La especificación oficial de WebGPU |
| [WGSL Spec (W3C)](https://www.w3.org/TR/WGSL/) | Especificación | Especificación del lenguaje de shaders |
| [wgpu-native](https://github.com/gfx-rs/wgpu-native) | GitHub | Implementación nativa de WebGPU en C |
| [Learn WebGPU (Élie Michel)](https://eliemichel.github.io/LearnWebGPU/) | Tutorial | Tutorial exhaustivo de WebGPU con C/C++ |
| [Shadertoy](https://www.shadertoy.com/) | Playground | Inspiración y aprendizaje de shaders |
| [WebGPU Fundamentals](https://webgpufundamentals.org/) | Tutorial | Conceptos fundamentales de WebGPU bien explicados |

---

## 🧭 Metodología de cada módulo

Cada directorio seguirá siempre esta estructura:

```
0N_nombre_modulo/
├── README.md          ← teoría, diagramas, comparaciones Python↔C
├── ejemplos/          ← código de ejemplo que escribimos juntos
│   ├── ejemplo_01.c
│   └── ejemplo_02.c
├── ejercicios/        ← retos para resolver por tu cuenta
│   ├── ejercicio_01.c ← enunciado (con comentarios TODO)
│   └── ejercicio_02.c
├── soluciones/        ← se crean DESPUÉS de intentar los ejercicios
│   ├── solucion_01.c
│   └── solucion_02.c
└── Makefile           ← compila todo con `make` o `make clean`
```

**Flujo de trabajo por módulo:**
1. 📖 Leer `README.md` juntos (teoría con ejemplos visuales).
2. 💻 Escribir y compilar los ejemplos paso a paso.
3. 🧪 Resolver los ejercicios por tu cuenta.
4. ✅ Revisar las soluciones y discutir dudas.
5. ➡️ Siguiente módulo.

**¡Comenzamos con `01_hello_linux/` cuando estés lista!**
