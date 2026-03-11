# 12_valgrind_y_sanitizers — Detección de Errores de Memoria

*Valgrind, AddressSanitizer, UndefinedBehaviorSanitizer: encontrar leaks, accesos inválidos y undefined behavior antes de que causen problemas.*

## Contenido

### Teoría (`Theory/`)
1. `01_introduccion_valgrind.md` — Qué es Valgrind, uso básico, interpretar reportes, tipos de leaks
2. `02_errores_memoria.md` — Leak, invalid read/write, uninitialized, double free, use after free
3. `03_address_sanitizer.md` — ASan: compilar con -fsanitize=address, heap/stack overflow, ASan vs Valgrind
4. `04_undefined_behavior_sanitizer.md` — UBSan: integer overflow, division by zero, shifts, combinar sanitizers
5. `05_patrones_memoria_segura.md` — NULL after free, ownership, init/destroy, goto cleanup, checklist
6. `06_flujo_profesional.md` — Ciclo completo: compilación limpia → ASan → Valgrind → GDB → commit

### Ejemplos (`ejemplos/`)
15 programas: desde memory leak básico hasta un programa completo con 5 bugs para flujo profesional.

### Ejercicios (`ejercicios/`)
5 retos: encontrar leaks, accesos inválidos, UB con UBSan, implementar init/destroy, flujo profesional completo.
