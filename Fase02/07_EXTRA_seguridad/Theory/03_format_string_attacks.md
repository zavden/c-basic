# Format String Attacks

## El error más sutil

Un format string attack ocurre cuando pasas entrada del usuario directamente como primer argumento de `printf` (o funciones similares como `sprintf`, `fprintf`, `snprintf`).

```c
// VULNERABLE
char *input = get_user_input();
printf(input);            // Si input = "%x" → FUGA DE INFORMACIÓN

// SEGURO
printf("%s", input);      // input se trata como DATO, no como formato
```

## ¿Por qué es peligroso?

`printf` lee sus argumentos del stack. Si el formato contiene `%x`, `%s`, `%n`, pero no se pasaron argumentos correspondientes, `printf` lee **lo que haya en el stack**: variables locales, direcciones de retorno, datos sensibles.

```c
printf(user_input);
// Si user_input = "%x %x %x %x"
// printf lee 4 valores del stack y los imprime en hexadecimal
// Resultado: "bffff7a0 00000001 deadbeef 08048554"
// → El atacante puede ver el contenido de la memoria
```

## Especificadores peligrosos

| Especificador | Peligro |
|---------------|---------|
| `%x`, `%p` | **Leer** valores del stack (fuga de información) |
| `%s` | **Leer** strings de direcciones arbitrarias (crash o fuga) |
| `%n` | **Escribir** en memoria: escribe el número de bytes impresos hasta ahora en la dirección proporcionada |

`%n` es el más peligroso: permite **escritura arbitraria en memoria**, lo que puede llevar a ejecución de código.

## Ejemplo de ataque de lectura

```c
void vulnerable(char *nombre) {
    char saludo[100];
    snprintf(saludo, sizeof(saludo), "Hola %s\n", nombre);
    printf(saludo);  // VULNERABLE: saludo puede contener %x si nombre lo tenía
}
// Si nombre = "%x %x %x", saludo = "Hola %x %x %x\n"
// printf interpreta los %x y lee del stack
```

## Prevención

La regla es simple y absoluta:

```c
// MAL: NUNCA pases entrada del usuario como formato
printf(user_string);
fprintf(fp, user_string);
sprintf(buf, user_string);
snprintf(buf, sizeof(buf), user_string);

// BIEN: SIEMPRE usa un formato fijo
printf("%s", user_string);
fprintf(fp, "%s", user_string);
snprintf(buf, sizeof(buf), "%s", user_string);
```

## Detectar en el compilador

```bash
# GCC avisa cuando el formato no es un literal
gcc -Wformat -Wformat-security programa.c

# Aún mejor: tratar warnings como errores
gcc -Wformat -Wformat-security -Werror=format-security programa.c
```

GCC genera un warning:
```
warning: format not a string literal and no format arguments [-Wformat-security]
```

## Funciones afectadas

Todas las funciones de la familia `printf`:
- `printf`, `fprintf`, `sprintf`, `snprintf`
- `vprintf`, `vfprintf`, `vsprintf`, `vsnprintf`
- `syslog` (en programación de sistemas)

También `scanf` y variantes, aunque el riesgo es diferente.
