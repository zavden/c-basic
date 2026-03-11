# AddressSanitizer (ASan)

## ¿Qué es?

AddressSanitizer es un detector de errores de memoria integrado en GCC y Clang. A diferencia de Valgrind, se compila directamente en tu ejecutable, haciéndolo **mucho más rápido** (solo 2x más lento vs 10-50x de Valgrind).

## Cómo usar

```bash
# Compilar con ASan
gcc -fsanitize=address -g -O0 -Wall -Wextra -std=c11 programa.c -o programa

# Ejecutar normalmente (no necesita comando especial)
./programa
```

Si hay un error de memoria, ASan imprime un reporte detallado y aborta el programa.

## ¿Qué detecta?

| Error | Valgrind | ASan |
|-------|----------|------|
| Heap buffer overflow | ✅ | ✅ |
| Stack buffer overflow | ❌ | ✅ |
| Use after free | ✅ | ✅ |
| Double free | ✅ | ✅ |
| Memory leaks | ✅ | ✅ (con LeakSanitizer) |
| Use of uninitialized | ✅ | ❌ (usar MSan) |
| Global buffer overflow | ❌ | ✅ |

**ASan detecta cosas que Valgrind no** (stack overflow, global overflow) y viceversa (variables no inicializadas).

## Ejemplo de reporte

```c
int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    return arr[10];  // Stack buffer overflow
}
```

ASan reporta:
```
=================================================================
==12345==ERROR: AddressSanitizer: stack-buffer-overflow on address 0x...
READ of size 4 at 0x... thread T0
    #0 0x... in main programa.c:3
    #1 0x... in __libc_start_main

Address 0x... is located in stack of thread T0 at offset 68 in frame
    #0 0x... in main programa.c:1

  This frame has 1 object(s):
    [32, 52) 'arr' (line 2)    <== Memory access at offset 72 overflows this variable
```

ASan te dice:
- **Tipo de error**: stack-buffer-overflow
- **Línea exacta**: programa.c:3
- **Variable afectada**: `arr` en línea 2
- **Detalles**: acceso en offset 72, pero `arr` termina en offset 52

## LeakSanitizer (integrado en ASan)

ASan incluye LeakSanitizer por defecto en Linux:

```c
int main() {
    int *p = malloc(100);
    return 0;  // Leak: no se hizo free(p)
}
```

```
=================================================================
==12345==ERROR: LeakSanitizer: detected memory leaks

Direct leak of 100 byte(s) in 1 object(s) allocated from:
    #0 0x... in malloc
    #1 0x... in main programa.c:2
```

## ASan vs Valgrind: ¿cuál usar?

| Situación | Recomendación |
|-----------|---------------|
| Desarrollo diario | ASan (más rápido) |
| Variables no inicializadas | Valgrind |
| Stack overflows | ASan |
| Análisis exhaustivo pre-release | Valgrind |
| CI/CD (integración continua) | ASan (más rápido) |

**Recomendación**: usa ASan durante desarrollo, Valgrind para verificación final.

## En Makefile

```makefile
# Target especial para sanitizers
sanitize: CFLAGS += -fsanitize=address -fno-omit-frame-pointer
sanitize: all

# Compilar: make sanitize
```

## En CMake

```cmake
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(mi_app PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(mi_app PRIVATE -fsanitize=address)
endif()
```

## Nota importante

**No mezclar ASan con Valgrind**: ejecutar un programa compilado con `-fsanitize=address` bajo Valgrind produce resultados incorrectos. Usa uno u otro, nunca ambos a la vez.
