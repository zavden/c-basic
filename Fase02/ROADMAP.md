# 📌 ROADMAP FASE 02: El Corazón de C — Memoria y Punteros

**Objetivo de la Fase**: Entender cómo C representa los datos en memoria RAM y cómo manipular direcciones explícitamente con punteros. Esta es la fase más importante de todo el curso porque aquí abandonamos definitivamente la abstracción cómoda de Python y empezamos a pensar como lo hacen WebAssembly, la CPU y las APIs de GPU: memoria lineal, direcciones, arrays contiguos, buffers y gestión manual del heap.

---

## 📂 Módulo 4: `04_punteros_basicos`
*Direcciones, desreferencias y paso por referencia.*

### 1. 📖 Teoría (`Theory/`)
- `01_memoria_ram.md`: Modelo mental de RAM como celdas con dirección y valor. Variables, direcciones hexadecimales y cómo visualizar la memoria.
- `02_operadores_direccion.md`: El operador `&` para obtener direcciones y `*` para desreferenciar. La diferencia crítica entre "la caja" y "la dirección de la caja".
- `03_tipos_de_punteros.md`: `int*`, `char*`, `float*`, `double*`, `void*`. Por qué el tipo del puntero importa para leer correctamente los bytes.
- `04_paso_por_referencia.md`: Cómo modificar variables desde funciones usando punteros. La evolución natural desde el paso por valor visto en `03_control_de_flujo`.
- `05_null_y_seguridad.md`: `NULL`, punteros sin inicializar, y por qué desreferenciar un puntero inválido produce un *segmentation fault*.
- `06_errores_comunes_punteros.md`: Confundir `*` y `&`, usar punteros no inicializados, dereferenciar `NULL`, y ejemplos típicos de crash.

### 2. 💻 Ejemplos Guiados (`examples/`)
1. `01_direccion_variable.c`: Imprimir dirección y valor con `%p` y `&`.
2. `02_declarar_puntero.c`: Declarar un puntero, asignarlo y ver su tamaño.
3. `03_desreferenciar_puntero.c`: Leer el valor apuntado con `*ptr`, inversa de `&` y `*`.
4. `04_modificar_via_puntero.c`: Escribir a través de un puntero, redirigir a otra variable.
5. `05_punteros_y_tipos.c`: `int*`, `float*`, `double*`, `char*` y por qué el tipo importa.
6. `06_punteros_y_funciones.c`: Paso por valor vs referencia, múltiples resultados via punteros.
7. `07_intercambio_con_punteros.c`: Swap clásico con función y punteros.
8. `08_puntero_null.c`: `NULL`, verificación, formas de comparar, función segura.
9. `09_puntero_no_inicializado.c`: Demostración segura de basura en punteros sin inicializar.
10. `10_const_y_punteros.c`: `const int*`, `int* const`, `const int* const` y regla mnemotécnica.
11. `11_void_pointer.c`: Puntero genérico, cast, función genérica con void*.
12. `12_puntero_a_puntero.c`: `int**`, niveles de indirección, modificar a través de doble puntero.
13. `13_aritmetica_punteros_intro.c`: `ptr+1` avanza sizeof(tipo) bytes, restar punteros.
14. `14_puntero_y_arrays_intro.c`: Decay de array a puntero, equivalencia `arr[i]` ↔ `*(arr+i)`.
15. `15_errores_clasicos.c`: Catálogo comentado de todos los errores típicos con punteros.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_duplicar_numero.c`: Recibe un entero y duplícalo desde una función usando punteros.
- `02_swap_manual.c`: Intercambia 2 números con una función `swap(int *a, int *b)`.
- `03_maximo_por_referencia.c`: Devuelve el mayor de 2 números escribiendo el resultado vía puntero.
- `04_validador_puntero_null.c`: Función segura que primero comprueba `NULL` antes de modificar.

---

## 📂 Módulo 5: `05_arrays_y_punteros`
*La identidad fundamental: un array se comporta como un puntero a su primer elemento.*

### 1. 📖 Teoría (`Theory/`)
- `01_arrays_en_memoria.md`: Cómo se almacenan de forma contigua en RAM.
- `02_decay_a_puntero.md`: Por qué el nombre del array "decae" a puntero a su primer elemento.
- `03_aritmetica_punteros.md`: `ptr + 1`, `ptr++`, y cómo el compilador avanza según el tamaño del tipo.
- `04_indice_vs_desreferencia.md`: Equivalencia `arr[i]` ↔ `*(arr + i)`.
- `05_arrays_en_funciones.md`: Pasar arrays a funciones y por qué no se copia todo el array.
- `06_multidimensionales_y_callbacks.md`: Arrays 2D y una introducción a punteros a funciones como base para callbacks.

### 2. 💻 Ejemplos Guiados (`examples/`)
1. `01_array_basico.c`: Declaración, inicialización, recorrido, distintas formas de inicializar.
2. `02_array_y_direccion.c`: `arr == &arr[0]`, direcciones contiguas, sizeof array vs puntero.
3. `03_aritmetica_punteros.c`: `ptr + n`, `ptr++`, `ptr--`, restar punteros, int* vs char*.
4. `04_equivalencia_indice_puntero.c`: `arr[i]` ↔ `*(arr+i)`, curiosidad `i[arr]`, escritura con ambas.
5. `05_recorrer_con_punteros.c`: 3 métodos de recorrido: índice, desplazamiento, puntero que avanza.
6. `06_pasar_array_funcion.c`: Pasar array + tamaño, const para solo lectura, modificar original.
7. `07_tamano_array_en_funcion.c`: Trampa sizeof en funciones, macro ARRAY_SIZE, pasar n siempre.
8. `08_array_2d.c`: Matriz row-major, acceso contiguo, equivalencia con punteros, sizeof 2D.
9. `09_array_como_buffer.c`: Arrays como buffers de bytes/floats, memset, memcpy, vertex buffer simulado.
10. `10_puntero_a_funcion.c`: Declarar, asignar, llamar, array de punteros a funciones (dispatch table).
11. `11_callback_simple.c`: typedef para callbacks, aplicar_a_pares, para_cada con distintas acciones.
12. `12_qsort_callback.c`: qsort de la stdlib con callback de comparación, ordenar ascendente/descendente.
13. `13_array_de_punteros.c`: `int *ptrs[]`, `char *dias[]` (array de strings), diferencia vs matriz 2D.
14. `14_limites_y_overflow.c`: Acceso fuera de límites, comportamiento indefinido, patrón de protección.
15. `15_typedef_puntero_funcion.c`: typedef avanzado, función que retorna puntero a función, dispatch.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_promedio_array.c`: Calcular promedio de un array de enteros.
- `02_buscar_maximo.c`: Encontrar el mayor recorriendo con punteros.
- `03_invertir_array.c`: Invertir un array in-place.
- `04_tabla_2d.c`: Imprimir una matriz usando bucles anidados.
- `05_callback_operaciones.c`: Pasar una función de operación a otra función.

---

## 📂 Módulo 6: `06_strings_en_c`
*Un string en C no es mágico: es solo un array de `char` terminado en `\0`.*

### 1. 📖 Teoría (`Theory/`)
- `01_string_como_char_array.md`: Representación interna con terminador nulo.
- `02_string_literal_vs_mutable.md`: Diferencia entre `char *msg = "hola"` y `char msg[] = "hola"`.
- `03_funciones_string_h.md`: `strlen`, `strcmp`, `strcpy`, `strncpy`, `snprintf`, `strcat`.
- `04_buffer_overflow.md`: Qué es un desbordamiento de buffer y por qué es tan peligroso.
- `05_lectura_segura.md`: `fgets` y patrones seguros frente a `scanf("%s")`.
- `06_comparacion_python_vs_c.md`: Concatenación, mutabilidad y gestión manual del espacio.

### 2. 💻 Ejemplos Guiados (`examples/`)
1. `01_string_basico.c`: Declarar, imprimir, distintas formas de declarar, string vacío.
2. `02_terminador_nulo.c`: Inspeccionar `\0`, array sin terminador, `\0` en medio del string.
3. `03_strlen_vs_sizeof.c`: strlen vs sizeof, trampa en funciones, espacio disponible en buffer.
4. `04_comparar_strings.c`: `==` compara direcciones, `strcmp` compara contenido, `strncmp`, orden lexicográfico.
5. `05_copiar_strings.c`: `strcpy`, `strncpy` con límite, por qué `=` no copia strings.
6. `06_concatenar_strings.c`: `strcat`, `strncat`, `snprintf` (recomendado), detectar truncamiento.
7. `07_string_mutable.c`: Modificar chars, toupper/tolower, reemplazar, censurar, recorrer con puntero.
8. `08_string_literal_peligro.c`: `char[]` mutable vs `char*` read-only, literales compartidos, const.
9. `09_leer_con_fgets.c`: fgets seguro, quitar `\n` con strcspn, verificar éxito.
10. `10_snprintf_formatear.c`: Formatear valores, construir rutas, detectar truncamiento, tabla formateada.
11. `11_buscar_en_string.c`: `strchr`, `strstr`, `strrchr`, `strcspn`, buscar todas las ocurrencias.
12. `12_recorrer_string_puntero.c`: Recorrer con puntero, analizar caracteres, strlen/strcpy manuales.
13. `13_strtok_separar.c`: Separar por delimitadores, parsear CSV, advertencias de strtok.
14. `14_conversion_numeros.c`: `atoi`, `atof`, `strtol` con validación, bases numéricas, número a string.
15. `15_errores_comunes_strings.c`: Catálogo de 8 errores típicos + reglas de oro.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_contar_vocales.c`: Recorrer un string y contar vocales (mayúsculas y minúsculas).
- `02_palindromo_simple.c`: Determinar si una palabra es palíndroma.
- `03_concatenador_seguro.c`: Unir nombre y apellido con `snprintf`, detectar truncamiento.
- `04_normalizar_minusculas.c`: Convertir letras mayúsculas a minúsculas manualmente.

---

## 📂 Módulo 7: `07_heap_y_memoria_dinamica`
*La memoria que el compilador no administra por ti: `malloc`, `calloc`, `realloc`, `free`.*

### 1. 📖 Teoría (`Theory/`)
- `01_stack_vs_heap.md`: Diferencias entre stack y heap, duración y tamaño.
- `02_malloc_y_null.md`: Reservar memoria y comprobar fallos con `NULL`.
- `03_calloc_y_realloc.md`: Inicialización a cero y redimensionado.
- `04_free_y_regla_de_oro.md`: Cada `malloc` necesita exactamente un `free`.
- `05_errores_de_memoria.md`: *memory leak*, *double free*, *use-after-free*, *buffer overflow*.
- `06_patrones_seguros_heap.md`: Inicializar, verificar, liberar y poner el puntero a `NULL`.

### 2. 💻 Ejemplos Guiados (`examples/`)
1. `01_malloc_basico.c`: Reservar un entero, verificar NULL, distintos tipos, stack vs heap.
2. `02_array_dinamico.c`: Array de tamaño decidido en ejecución, llenar, sumar, liberar.
3. `03_calloc_ceros.c`: malloc (basura) vs calloc (ceros), memset manual, contadores.
4. `04_realloc_crecer.c`: Redimensionar con variable temporal, trampa de reasignación.
5. `05_liberar_memoria.c`: Ciclo de vida, free(NULL) seguro, liberar múltiples bloques.
6. `06_memory_leak.c`: Leaks intencionales documentados, sobrescribir puntero, Valgrind.
7. `07_double_free.c`: Double free comentado, prevención con NULL, dos punteros al mismo bloque.
8. `08_use_after_free.c`: Use-after-free documentado, reasignación de memoria liberada.
9. `09_string_dinamico.c`: malloc+strcpy, strdup, snprintf con tamaño calculado, leer del usuario.
10. `10_patron_seguro_completo.c`: Macro FREE_SAFE, goto cleanup, patrón IACL.
11. `11_array_crece_dinamico.c`: Struct ArrayDinamico con append/realloc (simula list de Python).
12. `12_array_strings_heap.c`: char** en heap, reservar/modificar/liberar strings individuales.
13. `13_matriz_dinamica.c`: Matriz 2D dinámica con int**, crear/imprimir/liberar.
14. `14_valgrind_ejemplo.c`: Programa con errores controlados (#define MODO) para probar Valgrind.
15. `15_resumen_heap.c`: Resumen práctico de malloc/calloc/realloc/free + tabla de errores.

### 3. 🎯 Retos del Estudiante (`student/`)
- `01_array_dinamico_usuario.c`: Crear un array dinámico de tamaño leído por teclado.
- `02_promedio_heap.c`: Reservar `n` floats, leerlos y calcular promedio.
- `03_redimensionar_lista.c`: Ampliar un array con `realloc`.
- `04_string_heap.c`: Leer una palabra y copiarla en memoria dinámica.
- `05_liberacion_segura.c`: Reservar varios bloques y liberarlos correctamente.

---

## � Módulo EXTRA: `07_EXTRA_seguridad`
*Buenas prácticas de seguridad en C: todo lo que puede salir mal y cómo prevenirlo.*

### 1. 📖 Teoría (`Theory/`)
- `01_amenazas_en_c.md`: Las 5 grandes amenazas: buffer overflow, format string, integer overflow, use-after-free, null deref.
- `02_buffer_overflow_en_detalle.md`: Anatomía del stack, cómo funciona el exploit, stack smashing, tipos de overflow.
- `03_format_string_attacks.md`: Printf como vector de ataque, especificadores peligrosos (%x, %n), prevención.
- `04_integer_overflow.md`: Rangos fijos, signed UB vs unsigned wrapping, overflow en cálculos de malloc.
- `05_entrada_del_usuario.md`: Validación de strings, números, índices y tamaños. Nunca confiar en la entrada.
- `06_herramientas_y_flags.md`: Flags de GCC por niveles, Valgrind, ASan, UBSan, cppcheck, Makefile defensivo.

### 2. 💻 Ejemplos Demostrativos (`examples/`)
1. `01_buffer_overflow_stack.c`: Overflow en el stack, strncpy/snprintf como protección, corrupción de variables vecinas.
2. `02_gets_vs_fgets.c`: gets eliminada en C11, fgets seguro, scanf con/sin límite.
3. `03_format_string_vuln.c`: Printf(input) vs printf("%s", input), lectura/escritura del stack, flag -Wformat-security.
4. `04_integer_overflow.c`: Signed UB, unsigned wrapping, overflow en tamaño de malloc, verificación previa.
5. `05_validar_entrada_numeros.c`: atoi (inseguro) vs strtol (seguro), función leer_int_seguro completa.
6. `06_validar_indices.c`: Funciones acceso_seguro/escritura_segura, verificación de rango, índices negativos.
7. `07_strcpy_vs_snprintf.c`: Tabla comparativa de funciones inseguras vs seguras, reemplazos recomendados.
8. `08_null_check_pattern.c`: Verificar malloc, argumentos, fopen, retornos; función defensiva completa.
9. `09_const_correctness.c`: Los 4 niveles de const con punteros, protección en funciones, documentación de intención.
10. `10_dangling_pointer.c`: Retornar &local, use-after-free, scope terminado, alias peligroso.
11. `11_safe_malloc_wrapper.c`: malloc_seguro, calloc_seguro, realloc_seguro, FREE_SAFE macro, strdup_seguro.
12. `12_stack_canary.c`: Simulación de canario manual, explicación de -fstack-protector, ASLR, NX, PIE.
13. `13_sanitizer_demo.c`: Programa con errores controlados (#define MODO) para ASan y UBSan.
14. `14_defensive_function.c`: Función insegura vs segura lado a lado, checklist completa.
15. `15_compilacion_segura.c`: Guía de flags por niveles (0-3), herramientas externas, Makefile defensivo.

> **Nota:** Este módulo no incluye retos del estudiante (`student/`) porque es un capítulo de buenas prácticas y patrones defensivos, no de resolución de problemas.

---

## �🗂️ Estructura esperada de la Fase 02

Cada módulo mantendrá la convención ya usada en la Fase 01:

```text
Fase02/
├── ROADMAP.md
├── 04_punteros_basicos/
│   ├── Theory/
│   ├── examples/
│   └── student/
├── 05_arrays_y_punteros/
│   ├── Theory/
│   ├── examples/
│   └── student/
├── 06_strings_en_c/
│   ├── Theory/
│   ├── examples/
│   └── student/
├── 07_heap_y_memoria_dinamica/
│   ├── Theory/
│   ├── examples/
│   └── student/
└── 07_EXTRA_seguridad/
    ├── Theory/
    └── examples/
```

**Nota importante**: Esta fase es la base conceptual directa para WebAssembly y WebGPU. Si aquí entiendes de verdad direcciones, arrays contiguos, strings como bytes y heap manual, después entenderás por qué Wasm usa memoria lineal y por qué WebGPU trabaja con buffers y descriptores en bruto.
