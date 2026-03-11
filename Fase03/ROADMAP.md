# Fase 3: Structs, Entrada/Salida y Build Systems
*Organizar datos complejos y modernizar el flujo de compilación. Base directa para las APIs de WebGPU.*

---

## 📂 Módulo 8: `08_structs_y_enums`
*Agrupar datos relacionados, crear constantes con nombre, y dominar el patrón descriptor de WebGPU.*

### 1. 📖 Teoría (`Theory/`)
- `01_struct_basico.md`: Qué es un struct, declaración, sizeof, padding, alineación, comparación Python.
- `02_typedef_struct.md`: Alias con typedef, auto-referencia (listas enlazadas), convenciones de nombres.
- `03_enum.md`: Constantes nombradas, valores automáticos/explícitos, flags bitwise, Python Enum vs C enum.
- `04_punteros_a_structs.md`: Operador `->`, pasar por puntero vs valor, const correctness, patrón constructor.
- `05_structs_anidadas.md`: Structs dentro de structs, memoria contigua, patrón descriptor de WebGPU.
- `06_designated_initializers.md`: `.campo = valor` (C99), campos omitidos, compound literals, arrays.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_struct_declaracion.c`: Declarar, sizeof, offsetof, padding, direcciones.
2. `02_struct_inicializar.c`: 7 formas de inicializar: posicional, designated, parcial, cero, copia.
3. `03_struct_acceso_campos.c`: Leer/escribir campos, funciones con structs, compound literals.
4. `04_typedef_struct.c`: typedef limpio, auto-referencia (lista enlazada), tagged union con enum.
5. `05_enum_basico.c`: Valores automáticos, explícitos, mixtos, switch, enum como int.
6. `06_enum_maquina_estados.c`: Máquina de estados de juego, flags bitwise con potencias de 2.
7. `07_puntero_a_struct.c`: Operador `->` vs `(*ptr).`, funciones con const, patrón init.
8. `08_struct_en_funcion.c`: Pasar por valor vs puntero, normalizar, constructor, struct grande.
9. `09_array_de_structs.c`: Catálogo de productos, buscar, modificar, valor total.
10. `10_struct_anidada.c`: Vec2/Color/Particula, simulación de partículas, Mundo con array.
11. `11_designated_initializers.c`: Patrón WebGPU, compound literal, arrays sparse, zero-init.
12. `12_struct_y_malloc.c`: Constructor/destructor en heap, char* vs char[], shallow vs deep copy.
13. `13_lista_dinamica_structs.c`: Catálogo dinámico con realloc, buscar, API completa.
14. `14_struct_con_string.c`: char[] fijo vs char* flexible, trade-offs, peligro de shallow copy.
15. `15_mini_inventario.c`: Mini-proyecto: inventario con enum categorías, búsqueda, resumen.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_punto_2d.c`: Punto2D con distancia, mover, punto medio.
- `02_estudiante.c`: Array de estudiantes, promedios, encontrar el mejor.
- `03_maquina_estados.c`: Semáforo con enum y transiciones automáticas.
- `04_agenda_contactos.c`: Agenda dinámica con malloc/realloc, buscar, eliminar.
- `05_descriptor_simulado.c`: Simular patrón descriptor de WebGPU con structs anidados.

---

## 📂 Módulo 9: `09_file_io`
*Entrada y salida de archivos: leer, escribir, y el patrón de carga de shaders para WebGPU.*

### 1. 📖 Teoría (`Theory/`)
- `01_fopen_fclose.md`: Abrir/cerrar archivos, modos de apertura, verificar NULL, texto vs binario.
- `02_lectura_texto.md`: fgets (segura), fscanf, fgetc, patrón fgets+sscanf, EOF.
- `03_escritura_texto.md`: fprintf, fputs, fputc, modos w/a, buffering, stdout/stderr como FILE*.
- `04_archivos_binarios.md`: fread/fwrite, structs en binario, portabilidad, texto vs binario.
- `05_leer_archivo_completo.md`: Patrón fseek+ftell+malloc+fread, fseek con SEEK_SET/CUR/END, carga de shaders.
- `06_errores_y_buenas_practicas.md`: Errores comunes (no cerrar, while(!feof), modo "w"), goto cleanup, perror, checklist.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_fopen_fclose.c`: Abrir/cerrar, lectura/escritura/append, archivo inexistente, archivos estándar.
2. `02_leer_linea_por_linea.c`: fgets con buffer grande/pequeño, quitar \n, detectar EOF.
3. `03_fprintf_escritura.c`: Reporte formateado, CSV, fputs/fputc.
4. `04_fscanf_lectura.c`: fscanf básico, problema con espacios, solución fgets+sscanf, contar palabras.
5. `05_fgetc_caracter.c`: Leer char por char, mini wc, copiar archivo, ungetc.
6. `06_modos_apertura.c`: Demostración de "w" (trunca), "a" (append), "r", "r+", comparación.
7. `07_fread_fwrite_binario.c`: Escribir/leer structs, arrays, lectura parcial, texto vs binario tamaño.
8. `08_fseek_ftell.c`: SEEK_SET/CUR/END, rewind, tamaño de archivo, acceso aleatorio binario.
9. `09_leer_archivo_completo.c`: Función leer_archivo reutilizable, cargar shader WGSL simulado.
10. `10_perror_y_errno.c`: errno, perror, strerror, códigos comunes, patrón con strtol.
11. `11_leer_config.c`: Parser de archivo clave=valor, comentarios, obtener string/int con default.
12. `12_copiar_archivo.c`: Byte a byte vs bloques de 4KB, verificar igualdad, comparación rendimiento.
13. `13_append_log.c`: Patrón de logging con timestamp, append, contar errores.
14. `14_stdin_stdout_stderr.c`: Los 3 FILE* globales, buffering, fflush, redirección desde shell.
15. `15_resumen_file_io.c`: Tabla de funciones, modos, patrón completo, checklist.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_contar_lineas_palabras.c`: Mini wc con fgetc, argumentos de línea de comandos.
- `02_invertir_lineas.c`: Leer todas las líneas a memoria, escribir en orden inverso.
- `03_guardar_structs_binario.c`: Guardar/cargar array de structs con fwrite/fread.
- `04_buscar_en_archivo.c`: Mini grep con strstr, número de línea.
- `05_cargar_shader.c`: Implementar leer_archivo y simular carga de shader WebGPU.

---

## 📂 Módulo 10: `10_cmake_y_proyectos`
*Build systems profesionales: Makefiles avanzados, CMake, scripts, Git, y estructura para WebGPU.*

### 1. 📖 Teoría (`Theory/`)
- `01_makefile_avanzado.md`: Variables, $@/$</$^, compilación separada, -MMD, debug/release.
- `02_compilacion_separada.md`: Headers (.h) vs source (.c), #include, header guards, proceso de compilación.
- `03_cmake_basico.md`: CMakeLists.txt, add_executable, find_package, Make vs CMake.
- `04_estructura_proyecto.md`: src/, include/, build/, assets/, convención profesional.
- `05_scripts_bash.md`: build.sh, run.sh, chmod +x, set -e, shebang, variables.
- `06_git_basico.md`: init, add, commit, log, diff, .gitignore, flujo de trabajo.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
Cada ejemplo es un **mini-proyecto** con su propio Makefile o CMakeLists.txt:

1. `01_makefile_variables/`: Variables CC, CFLAGS, OBJ; compilación separada básica.
2. `02_makefile_patrones/`: Reglas de patrón %.o:%.c, $@/$</$^, target info.
3. `03_header_guards/`: Múltiples headers que se incluyen entre sí, #ifndef/#define.
4. `04_makefile_autodeps/`: -MMD -MP para dependencias automáticas de headers.
5. `05_makefile_debug_release/`: ifeq DEBUG, sanitizers, -O2 vs -O0.
6. `06_cmake_basico/`: CMakeLists.txt mínimo de 3 líneas.
7. `07_cmake_multi_archivo/`: src/ + include/ con CMake.
8. `08_cmake_flags/`: Generator expressions, Debug/Release en CMake.
9. `09_build_script/`: build.sh, run.sh, clean.sh con CMake.
10. `10_gitignore/`: Ejemplo completo de .gitignore para C+CMake.
11. `11_git_workflow/`: Referencia de comandos Git con comentarios.
12. `12_estructura_src_include/`: Convención src/ + include/ con Makefile -I.
13. `13_cmake_estructura_pro/`: Proyecto completo: CMake, renderer, shader_loader, assets WGSL.
14. `14_makefile_completo/`: Makefile "production-ready": auto-deps, build dirs, debug/release.
15. `15_template_webgpu/`: Template de proyecto WebGPU simulado (base para Fase04).

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_makefile_multi_archivo/`: Crear Makefile para calculadora multi-archivo.
- `02_cmake_basico/`: Crear CMakeLists.txt para conversor de unidades.
- `03_build_script/`: Crear build.sh y run.sh para proyecto con CMake.
- `04_gitignore/`: Crear .gitignore adecuado para proyecto C+CMake.
- `05_proyecto_completo/`: Proyecto completo desde cero: procesador de texto con estadísticas.

---

## 🗂️ Estructura de cada módulo

```text
0N_nombre_modulo/
├── README.md
├── Theory/
│   ├── 01_tema.md
│   └── ...
├── ejemplos/
│   ├── 01_ejemplo.c
│   └── ...
├── ejercicios/
│   ├── 01_reto.c
│   └── ...
├── soluciones/
│   └── (se crean DESPUÉS de intentar los ejercicios)
└── Makefile
```
