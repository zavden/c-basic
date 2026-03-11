# UndefinedBehaviorSanitizer (UBSan)

## ¿Qué es Undefined Behavior?

En C, ciertos comportamientos están **indefinidos** por el estándar: el compilador puede hacer cualquier cosa, incluyendo "funcionar" en tu máquina pero fallar en otra.

Ejemplos de undefined behavior:
- Overflow de enteros con signo.
- Desplazamiento de bits fuera de rango.
- División por cero.
- Desreferenciar puntero NULL.
- Acceso fuera de límites de array.
- Usar un valor después de que su variable se destruyó.

## El peligro

```c
int x = INT_MAX;
x = x + 1;  // Undefined behavior: overflow de int con signo
printf("%d\n", x);
// En tu máquina: imprime -2147483648 (wrap around)
// Con -O2: el compilador podría eliminar este código completamente
// En otra arquitectura: crash
```

El compilador ASUME que el undefined behavior NUNCA ocurre. Si ocurre, todo es posible.

## Cómo usar UBSan

```bash
# Compilar con UBSan
gcc -fsanitize=undefined -g -O0 -Wall -Wextra -std=c11 programa.c -o programa

# Ejecutar
./programa
```

## ¿Qué detecta?

- **Signed integer overflow**: `INT_MAX + 1`
- **Division by zero**: `x / 0`
- **Shift out of bounds**: `1 << 33` (para int de 32 bits)
- **Out-of-bounds array access**: (con `-fsanitize=bounds`)
- **Null pointer dereference**: `*NULL`
- **Misaligned pointer**: acceso no alineado
- **Invalid bool value**: bool con valor que no es 0 ni 1
- **Signed integer truncation**: truncamiento con pérdida
- **Unreachable code reached**: `__builtin_unreachable()` ejecutado

## Ejemplo de reporte

```c
#include <limits.h>
int main() {
    int x = INT_MAX;
    int y = x + 1;  // Overflow
    return y;
}
```

UBSan reporta:
```
programa.c:4:15: runtime error: signed integer overflow:
2147483647 + 1 cannot be represented in type 'int'
```

Claro y directo: te dice la línea, la operación exacta y por qué es undefined.

## Combinar sanitizers

Puedes usar ASan y UBSan juntos:

```bash
gcc -fsanitize=address,undefined -g -O0 -Wall -Wextra programa.c -o programa
```

Esto detecta tanto errores de memoria como undefined behavior.

## Flags útiles

```bash
# UBSan básico
-fsanitize=undefined

# UBSan + abortar en el primer error (para depurar con GDB)
-fsanitize=undefined -fno-sanitize-recover=all

# ASan + UBSan juntos
-fsanitize=address,undefined

# Todo junto con info extra
-fsanitize=address,undefined -fno-omit-frame-pointer -g -O0
```

## En Makefile

```makefile
SANITIZE_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

sanitize: CFLAGS += $(SANITIZE_FLAGS)
sanitize: LDFLAGS += $(SANITIZE_FLAGS)
sanitize: all
```

## UB comunes en código de principiantes

```c
// 1. Overflow silencioso
for (int i = 0; i < n * n; i++)  // n*n puede hacer overflow si n es grande

// 2. Shift peligroso
int mask = 1 << 31;  // UB si int es de 32 bits (el bit de signo)

// 3. Array VLA con tamaño 0
int n = 0;
int arr[n];  // Tamaño 0 es UB

// 4. Modificar string literal
char *s = "hola";
s[0] = 'H';  // UB: los string literals son de solo lectura
```
