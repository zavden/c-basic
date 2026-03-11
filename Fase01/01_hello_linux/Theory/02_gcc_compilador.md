# GCC: El Compilador de GNU

GCC (*GNU Compiler Collection*) es la herramienta que traduce tu código humano (`.c`) a código máquina binario (`0`s y `1`s) que tu sistema Debian entiende.

## Sintaxis Básica

```bash
gcc archivo.c
```
Si ejecutas eso, GCC compilará `archivo.c` y creará mágicamente un archivo llamado `a.out` (Assembler Output).
Luego lo ejecutas con `./a.out`.

### Dando nombre al archivo de salida (`-o`)
Llamarle `a.out` a todo es mala idea. Usamos la bandera (flag) `-o` (output):
```bash
gcc archivo.c -o mi_programa
```
Ahora se genera `./mi_programa`.

## Warnings vs Errores

En Python, si tienes un error lógico (ej. sumas un texto y un número), el programa corre hasta chocar con el error y crashea.
En C, GCC analiza el código antes de que corra.

*   **Error:** Hay algo que rompe las reglas absolutas de sintaxis (falta un `;`, variable que no existe). GCC **se niega** a compilar y no genera el binario.
*   **Warning (Advertencia):** El código es sintácticamente válido, pero parece que estás cometiendo un error lógico (ej. una variable se declara pero nunca se usa). GCC **creará el binario de todas formas**, pero te avisará.

**REGLA DE ORO:** Nunca ignores un warning en C. En C, los warnings suelen ser crashes inminentes o bugs de seguridad graves.

### Flags de control estricto

Para programadores serios, obligamos a GCC a que nos avise de todas las cosas dudosas, usando banderas (flags):
*   `-Wall`: Activa los Warnings predominantes ("All").
*   `-Wextra`: Activa Warnings extra más pedantes.
*   `-std=c11`: Forza a usar el estándar moderno C11.

```bash
gcc -Wall -Wextra -std=c11 archivo.c -o programa
```
Si quieres obligarte a ti mismo a ser perfecto, añade `-Werror`: esto transforma todos los warnings en errores y bloquea la compilación si hay aunque sea un pequeño aviso.
