# 📌 ROADMAP FASE 04: Depuración y Herramientas Profesionales

**Objetivo de la Fase**: Aprender a encontrar, aislar y corregir bugs en programas C usando herramientas reales de desarrollo profesional. Esta fase convierte todo lo aprendido hasta ahora en una práctica sostenible: no solo escribir código, sino saber depurarlo con método.

---

## 📂 Módulo 11: `11_gdb_debugger`
*El depurador de GNU: breakpoints, stepping, inspección de variables, backtrace y diagnóstico de crashes.*

### 1. 📖 Teoría (`Theory/`)
- `01_compilar_con_debug.md`: Flag -g, -O0 vs -O2, símbolos de depuración, configuración en Makefile y CMake.
- `02_comandos_basicos_gdb.md`: run, break, next, step, continue, finish, quit, info, list, atajos.
- `03_inspeccionar_variables.md`: print (formatos hex/bin/char), display, watch, x (examinar memoria), ptype.
- `04_breakpoints_avanzados.md`: Condicionales, temporales, ignore, commands automáticos, watchpoints, catchpoints.
- `05_backtrace_y_segfault.md`: bt, frame, up/down, diagnóstico de NULL, OOB, use-after-free, core dumps.
- `06_flujo_de_depuracion.md`: Método científico para bugs, tipos de bugs y estrategias, checklist, GDB vs printf.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_primer_gdb.c`: Primera sesión GDB: break main, run, next, print.
2. `02_breakpoints.c`: Breakpoints en bucles, breakpoints condicionales.
3. `03_step_vs_next.c`: Diferencia entre step (entra en funciones) y next (las salta).
4. `04_print_variables.c`: Inspeccionar int, float, char, strings con distintos formatos.
5. `05_print_punteros.c`: Inspeccionar punteros, arrays, memoria dinámica, aritmética de punteros.
6. `06_print_structs.c`: Inspeccionar structs, arrays de structs, structs anidados.
7. `07_segfault_null.c`: Bug intencional: dereference de puntero NULL, diagnosticar con bt.
8. `08_segfault_array.c`: Bug intencional: acceso fuera de límites, off-by-one.
9. `09_bug_logico.c`: Bug lógico: resultado incorrecto sin crash (división entera, >= vs >).
10. `10_bucle_infinito.c`: Bug intencional: bucle infinito, Ctrl+C + bt para diagnosticar.
11. `11_watchpoints.c`: Watchpoints: GDB se detiene cuando una variable cambia de valor.
12. `12_break_condicional.c`: Breakpoints condicionales en arrays grandes.
13. `13_multi_archivo_debug.c`: Depurar funciones de vectores 3D con step/finish/bt.
14. `14_backtrace_profundo.c`: Recursión, cadena de llamadas, stack overflow controlado.
15. `15_sesion_completa.c`: Programa con 4 bugs (lógico, off-by-one, leak, crash) para sesión completa.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_encontrar_segfault.c`: Encontrar la línea exacta de un segfault con bt y print.
- `02_corregir_bug_logico.c`: Encontrar 3 bugs lógicos en funciones de números primos.
- `03_inspeccionar_memoria.c`: Explorar structs, arrays y punteros con print, ptype, x.
- `04_depurar_lista.c`: Encontrar 3 bugs en una lista enlazada (init, leak, bucle infinito).
- `05_sesion_completa.c`: Gestor de tareas con 4 bugs: segfault, lógico, leak, bucle infinito.

---

## 📂 Módulo 12: `12_valgrind_y_sanitizers`
*Detección de leaks, accesos inválidos y undefined behavior con Valgrind, ASan y UBSan.*

### 1. 📖 Teoría (`Theory/`)
- `01_introduccion_valgrind.md`: Qué es Valgrind, uso básico, interpretar reportes, tipos de leaks (definitely/indirectly/possibly/still reachable).
- `02_errores_memoria.md`: Leak, invalid read/write, uninitialized, double free, use after free, invalid free. Resumen visual.
- `03_address_sanitizer.md`: ASan: -fsanitize=address, heap/stack/global overflow, LeakSanitizer, ASan vs Valgrind, integración en Makefile/CMake.
- `04_undefined_behavior_sanitizer.md`: UBSan: integer overflow, division by zero, shifts, combinar ASan+UBSan, UB comunes en principiantes.
- `05_patrones_memoria_segura.md`: NULL after free, verificar malloc, ownership, init/destroy, goto cleanup, arrays con tamaño, checklist.
- `06_flujo_profesional.md`: Ciclo completo: -Wall → ASan+UBSan → Valgrind → GDB → commit. Makefile profesional, script de verificación.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_memory_leak_basico.c`: malloc sin free, reporte de Valgrind.
2. `02_invalid_read_write.c`: Acceso fuera de límites en heap.
3. `03_use_after_free.c`: Acceder a memoria ya liberada.
4. `04_double_free.c`: Liberar la misma memoria dos veces.
5. `05_uninitialized_value.c`: Variables y malloc sin inicializar.
6. `06_leak_en_bucle.c`: Leak acumulativo en un render loop simulado.
7. `07_asan_heap_overflow.c`: Buffer overflow en heap detectado por ASan.
8. `08_asan_stack_overflow.c`: Buffer overflow en stack (solo ASan, no Valgrind).
9. `09_ubsan_integer_overflow.c`: Overflow de int con signo detectado por UBSan.
10. `10_ubsan_division_cero.c`: División por cero y shifts fuera de rango.
11. `11_leak_en_struct.c`: Leak al no liberar miembros malloc'd de un struct.
12. `12_asan_y_ubsan_juntos.c`: Combinar ambos sanitizers en una compilación.
13. `13_valgrind_limpio.c`: Programa correcto: 0 errores, 0 leaks (objetivo ideal).
14. `14_patron_init_destroy.c`: ArrayDinámico y StringBuilder con init/destroy pareados.
15. `15_flujo_completo.c`: Programa con 5 bugs para practicar el flujo profesional completo.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_encontrar_leaks.c`: Encontrar y corregir 3 memory leaks con Valgrind.
- `02_invalid_access.c`: Detectar 3 accesos inválidos con Valgrind y ASan, comparar reportes.
- `03_ubsan_bugs.c`: Encontrar 4 casos de undefined behavior con UBSan.
- `04_init_destroy.c`: Implementar init/destroy para un inventario con 0 leaks.
- `05_flujo_profesional.c`: Sistema de partículas con 5 bugs, aplicar flujo completo.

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
│   ├── 01_ejercicio.c
│   └── ...
├── soluciones/
│   └── .gitkeep
└── Makefile
```

**Nota**: Igual que en las fases previas, cada módulo tendrá teoría, ejemplos guiados, ejercicios, un `README.md` descriptivo y su propio `Makefile`.
