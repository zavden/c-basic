# 📌 ROADMAP FASE 01: Cimientos de C y Entorno Debian

**Objetivo de la Fase**: Abandonar la abstracción de Python para entender cómo interactuar de forma directa con el sistema operativo Linux usando el compilador **GCC** y las herramientas base de C. En esta fase no tocaremos "Punteros" explícitamente, sino que nos concentraremos en el ciclo de compilación, los tipos de datos en la memoria y las secuencias de control estándar.

---

## 📂 Módulo 1: `01_hello_linux`
*Conociendo nuestras nuevas herramientas (La Terminal y GCC)*

### 1. 📖 Teoría (`Theory/`)
Todos los recursos y comparaciones directas entre el intérprete de Python y el compilador de C:
- `01_la_terminal.md`: Comandos básicos de Linux. Redirección de salida (`>`, `|`), uso de la terminal integrada del editor y gestión de permisos/directorios.
- `02_gcc_compilador.md`: ¿Qué hace exactamente `gcc`? Warnings vs Errores, y los flags obligatorios que siempre deberías usar: `-Wall`, `-Wextra`, `-Werror` (opcionalmente) y `-std=c11`.
- `03_ciclo_compilacion.md`: El corazón de C. Preprocesador (`-E`) -> Ensamblador (`-S`) -> Fichero Objeto (`-c`) -> Linker (el ejecutable final). 

### 2. 💻 Ejemplos Guiados (`examples/`)
11 ejercicios minimalistas que programaremos, compilaremos y desmenuzaremos juntos:
1. `01_hola_mundo.c`: Estructura base requerida.
2. `02_comentarios.c`: Bloque y línea.
3. `03_printf_basico.c`: Escribiendo al dispositivo estándar de salida.
4. `04_printf_multiples_lineas.c`: Manejo de saltos de línea y concatenación visual.
5. `05_caracteres_escape.c`: `\n`, `\t`, `\\`, `\"`.
6. `06_retorno_main.c`: Por qué `main` devuelve un entero y cómo verificar el código de salida en Linux (`echo $?`).
7. `07_errores_sintaxis.c`: Ejemplo intencionado para aprender a leer los mensajes de GCC.
8. `08_warnings_compilador.c`: Por qué ignorar warnings es el fin en C.
9. `09_flags_gcc.c`: Experimento usando `-Wall` y `-O2`.
10. `10_preprocesador_E.c`: Exportando la fase de preprocesamiento.
11. `11_ensamblador_S.c`: Leyendo código ensamblador puro y entender "lo que la máquina lee".

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_tarjeta_presentacion.c`: Usa múltiples `printf` para imprimir en la terminal una tarjeta ASCII de presentación personal sin warnings al compilar.
- `02_arte_ascii.c`: Un dibujo ASCII completo usando caracteres de escape y múltiples líneas.
- `03_reparar_codigo.c`: Un archivo repleto de errores graves donde debes usar los mensajes de la terminal (GCC) como tu único mapa para corregirlos.

---

## 📂 Módulo 2: `02_tipos_y_variables`
*La primera gran diferencia con Python: El Sistema de Tipos Estático Fijo.*

### 1. 📖 Teoría (`Theory/`)
- `01_tipos_primitivos.md`: `int`, `float`, `double`, `char`. Tamaños típicos del estándar y los límites de la RAM según los bytes del tipo.
- `02_stdint.md`: ¡CRÍTICO para WebAssembly / WebGPU! Uso profundo de `<stdint.h>` para asegurar tamaños estáticos y deterministas (`int32_t`, `uint8_t`, etc.).
- `03_operadores_aritmeticos.md`: Operaciones base, el temido comportamiento del "módulo `%`" en negativos, e incremento/decremento (`++`, `--`).
- `04_operadores_logicos.md`: Evaluación corta o perezosa en `&&` y `||`.
- `05_operadores_bits.md`: AND, OR, XOR, SHIFTs (`&`, `|`, `^`, `<<`, `>>`). Cómo se manipulan las flags a bajo nivel en la GPU.
- `06_printf_scanf.md`: "Format specifiers". El uso correcto del `&` en `scanf` (la primera pista de que la memoria en C es manual).

### 2. 💻 Ejemplos Guiados (`examples/`)
15 ejemplos que exploraremos compendiando lo teórico:
1. `01_declarar_enteros.c` / `02_declarar_flotantes.c`: La declaración, asignación y precisión.
2. `03_sizeof_tipos.c`: Preguntándole a C cuánta RAM cuesta cada cosa en tiempo de compilación.
3. `04_uso_stdint.c`: Declarando banderas de 8 bits (`uint8_t`).
4. `05_constantes.c`: El keyword `const`.
5. `06_aritmetica.c` / `07_modulo_resto.c` / `08_incremento_decremento.c`: Casos base algebraicos.
6. `09_operadores_relacionales.c` / `10_operadores_logicos.c`: Buleanos sin la librería estricta `<stdbool.h>`.
7. `11_operadores_bits_and_or.c` / `12_operadores_bits_shift.c`: Manipulando bits individualmente. 
8. `13_formato_printf.c`: Redondeo de flotantes (`%.2f`) y alineación visual.
9. `14_lectura_scanf.c`: Introduciendo datos desde el teclado por consola stdio.
10. `15_casting_tipos.c`: Conversión de tipos explícita (`(float)var`) e implícita.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_calculadora_basica.c`: Pide 2 floats por teclado y aplica todos los operadores.
- `02_conversor_temperaturas.c`: Fórmulas aplicando casting y prioridad matemática para convertir de Celsius a Fahrenheit.
- `03_intercambio_variables.c`: Mítico ejercicio matemático: Invierte 2 valores de 2 variables temporales sin usar una 3era variable temporal extra. 
- `04_manipulador_bits.c`: Crea permisos (Flags) básicos usando SHIFTS combinados con Máscaras de Bits (AND logico). 

---

## 📂 Módulo 3: `03_control_de_flujo`
*Decisiones y Bucles limitados al alcance de la Estructura.*

### 1. 📖 Teoría (`Theory/`)
- `01_condicionales.md`: Anatomía de un `if-else` en C y falsedad universal (qué es verdad y qué es falso internamente). 
- `02_switch.md`: Condiciones por evaluación de constante entera, la gran trampa del `fallthrough` y la necesidad imperiosa del `break`.
- `03_bucles.md`: Construyendo con `for`, `while`, y el raro `do-while` que garantiza ejecutarse siempre, al menos, 1 sola vez.
- `04_funciones.md`: Declaraciones adelantadas ("Prototipos de Función"), el `return` en tipos estrictos y el límite del Paso por Valor (¿Por qué cambiar un argumento en una función no lo cambia globalmente en la otra?). 
- `05_preprocesador_avanzado.md`: Comandos `#define` lógicos y paramétricos. 
- `06_multiarchivo.md`: El puente para las grandes escalas: separando un gigante en múltiples `.c` unidos por declaraciones exportadas en `.h`. Guardas lógicas de inclusión (`#ifndef`).

### 2. 💻 Ejemplos Guiados (`examples/`)
15 ejercicios listos:
1. `01_if_else.c` / `02_if_anidado.c`.
2. `03_operador_ternario.c`: Reduciendo 4 líneas de condicional a 1.
3. `04_switch_basico.c` / `05_switch_fallthrough.c`.
4. `06_bucle_for.c` / `07_bucle_while.c` / `08_bucle_do_while.c`: Equivalencias.
5. `09_break_continue.c`: Rompiendo los ciclos de memoria.
6. `10_crear_funcion.c` / `11_pasar_argumentos.c`: Definición y Scope (alcance de variable local).
7. `12_retorno_funciones.c`: Tipos de finalización pura.
8. `13_prototipos.c`: Prometiendo al compilador la existencia futura de una función.
9. `14_macros_define.c` / `15_include_guards.h`: Teoría final de precompilación.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_adivina_numero.c`: Ciclo continuo combinando inputs y un rand().
- `02_calculadora_menu.c`: Un switch acoplado con un while continuo para lograr un menú CLI robusto. 
- `03_secuencia_fibonacci.c`: Un for clásico mostrando los primeros 'n' elementos definidos sin macros.
- `04_dibujar_figuras.c`: For-loops iterando coordenadas (anidados) para dibujar Cuadrados o Triángulos con el símbolo `*` (Arte generativo por consola).
- `05_validador_contrasenas.c`: Comprobaciones booleanas de parámetros requeridos (largo, mayuscula, signos) con `if-else / if` en cadena.
