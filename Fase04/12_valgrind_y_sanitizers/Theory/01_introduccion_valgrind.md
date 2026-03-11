# Introducción a Valgrind

## ¿Qué es Valgrind?

Valgrind es un framework de instrumentación que ejecuta tu programa en una CPU virtual, interceptando cada acceso a memoria. Su herramienta principal es **Memcheck**, que detecta:

- **Memory leaks**: memoria reservada con `malloc` que nunca se libera con `free`.
- **Invalid reads/writes**: acceder a memoria que no te pertenece.
- **Use of uninitialized values**: usar variables sin inicializar.
- **Double free**: llamar `free` dos veces sobre la misma dirección.
- **Mismatched free**: usar `free` con memoria no reservada con `malloc`.

## Instalación (Debian/Ubuntu)

```bash
sudo apt install valgrind
```

## Uso básico

```bash
# Compilar con -g para tener info de línea
gcc -g -O0 -Wall -Wextra -std=c11 programa.c -o programa

# Ejecutar con Valgrind
valgrind ./programa

# Con análisis completo de leaks
valgrind --leak-check=full ./programa

# Con toda la información posible
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./programa
```

## Interpretar la salida

```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 40 bytes in 1 blocks
==12345==   total heap usage: 3 allocs, 2 frees, 1,064 bytes allocated
==12345==
==12345== 40 bytes in 1 blocks are definitely lost in loss record 1 of 1
==12345==    at 0x...: malloc (vg_replace_malloc.c:...)
==12345==    by 0x...: crear_array (programa.c:15)
==12345==    by 0x...: main (programa.c:30)
```

- **`==12345==`**: PID del proceso (ignorar).
- **`in use at exit: 40 bytes`**: memoria no liberada al terminar.
- **`3 allocs, 2 frees`**: se hicieron 3 mallocs pero solo 2 frees → leak.
- **`definitely lost`**: memoria perdida con certeza (el peor caso).
- El **stack trace** muestra exactamente dónde se reservó la memoria perdida.

## Tipos de leaks

| Tipo | Significado | Gravedad |
|------|------------|----------|
| **definitely lost** | No hay ningún puntero que apunte a esta memoria | Alta |
| **indirectly lost** | Se pierde porque un bloque "definitely lost" apuntaba a ella | Alta |
| **possibly lost** | Hay un puntero que podría apuntar al interior del bloque | Media |
| **still reachable** | Hay un puntero que apunta a la memoria, pero no se liberó | Baja |

## Objetivo: "0 errors, 0 leaks"

```
==12345== HEAP SUMMARY:
==12345==     in use at exit: 0 bytes in 0 blocks
==12345==   total heap usage: 5 allocs, 5 frees, 200 bytes allocated
==12345==
==12345== All heap blocks were freed -- no leaks are possible
==12345==
==12345== ERROR SUMMARY: 0 errors from 0 contexts
```

Este es el resultado ideal. Cada `malloc` tiene su `free`.

## Limitaciones

- Valgrind hace el programa **10-50x más lento** (ejecuta en CPU virtual).
- Solo detecta errores **en código que se ejecuta** (no en ramas no alcanzadas).
- No disponible en macOS reciente ni Windows nativo.
- Alternativa más rápida: **AddressSanitizer** (siguiente teoría).
