# Buffer Overflow: El Enemigo Clásico

## ¿Qué es un buffer overflow?

Un **buffer overflow** (desbordamiento de buffer) ocurre cuando escribes más datos en un array de los que caben. Como C no verifica límites, los bytes extra se escriben **encima** de la memoria adyacente, corrompiendo variables, direcciones de retorno o datos de control.

```c
char buffer[5];
strcpy(buffer, "Esta cadena es mucho más larga que 5 bytes");
// Los bytes extra sobrescriben todo lo que está después de buffer en memoria
```

## ¿Por qué es tan peligroso?

### 1. Corrupción de datos silenciosa

```c
char password[8] = "secreto";
char buffer[4];

// Si el usuario escribe "AAAAAAA" en buffer:
strcpy(buffer, "AAAAAAA");
// Los bytes extra pueden sobrescribir password
// Ahora password contiene basura → bypass de autenticación
```

### 2. Crash (Segmentation fault)

Si sobrescribes suficiente memoria, eventualmente accedes a una zona protegida y el sistema operativo mata el proceso.

### 3. Ejecución de código arbitrario

En el peor caso (y el más explotado en la historia de la seguridad informática), un atacante puede sobrescribir la **dirección de retorno** en el stack y redirigir la ejecución a su propio código malicioso. Esto se llama **stack smashing** y es la base de innumerables exploits históricos.

## Funciones vulnerables

```c
// TODAS estas funciones son PELIGROSAS con entrada del usuario:
char buffer[10];

gets(buffer);                    // Lee sin límite → NUNCA USAR (eliminada en C11)
scanf("%s", buffer);             // Lee hasta espacio, sin límite de longitud
strcpy(buffer, fuente);          // Copia sin verificar tamaño
strcat(buffer, extra);           // Concatena sin verificar espacio
sprintf(buffer, "%s", datos);   // Formatea sin verificar tamaño
```

## Funciones seguras

```c
char buffer[10];

fgets(buffer, sizeof(buffer), stdin);         // Lee máximo sizeof(buffer)-1 chars
scanf("%9s", buffer);                          // Limita a 9 chars (deja espacio para \0)
strncpy(buffer, fuente, sizeof(buffer) - 1);  // Copia máximo n chars
buffer[sizeof(buffer) - 1] = '\0';            // strncpy no garantiza \0
strncat(buffer, extra, sizeof(buffer) - strlen(buffer) - 1);
snprintf(buffer, sizeof(buffer), "%s", datos); // Formatea con límite
```

## Protecciones modernas

Linux Debian incluye varias protecciones contra buffer overflow:

- **Stack canaries**: GCC pone un valor "canario" entre el buffer y la dirección de retorno. Si cambia, el programa aborta.
- **ASLR**: Las direcciones de memoria cambian en cada ejecución, dificultando exploits.
- **NX bit**: Marca el stack como no-ejecutable.
- **`-fstack-protector`**: Flag de GCC que activa los canarios.

Pero estas protecciones son **parches**, no soluciones. La verdadera solución es **nunca escribir más allá del buffer**.

## Regla de oro

> Toda función que escribe en un buffer DEBE recibir el tamaño del buffer como parámetro y respetarlo.

Usa `snprintf` para construir strings y `fgets` para leer entrada del usuario. Nunca uses `gets`, `strcpy` sin verificar, ni `sprintf` con datos no controlados.
