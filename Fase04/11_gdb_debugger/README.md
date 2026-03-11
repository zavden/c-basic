# 11_gdb_debugger — El Depurador de GNU

*Depuración interactiva con GDB: breakpoints, ejecución paso a paso, inspección de memoria y diagnóstico de crashes.*

## Contenido

### Teoría (`Theory/`)
1. `01_compilar_con_debug.md` — Flag -g, -O0 vs -O2, símbolos de depuración, Makefile/CMake
2. `02_comandos_basicos_gdb.md` — run, break, next, step, continue, finish, quit, atajos
3. `03_inspeccionar_variables.md` — print, display, watch, x, ptype, formatos hex/bin
4. `04_breakpoints_avanzados.md` — Condicionales, temporales, ignore, commands, watchpoints
5. `05_backtrace_y_segfault.md` — bt, frame, up/down, diagnóstico de NULL/OOB/use-after-free
6. `06_flujo_de_depuracion.md` — Método científico, tipos de bugs, tips, checklist, GDB vs printf

### Ejemplos (`ejemplos/`)
15 programas: desde la primera sesión GDB hasta programas con múltiples bugs para depuración completa.

### Ejercicios (`ejercicios/`)
5 retos: encontrar segfault, corregir bug lógico, inspeccionar memoria, depurar lista enlazada, sesión completa.
