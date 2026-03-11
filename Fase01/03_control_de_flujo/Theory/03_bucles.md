# Bucles: `for`, `while`, `do-while`

Los tres bucles de C hacen lo mismo conceptualmente (repetir código), pero cada uno tiene su caso de uso ideal.

## `for`: Cuando sabes cuántas veces repetir

```c
// Python:                        // C:
// for i in range(5):             for (int i = 0; i < 5; i++) {
//     print(i)                       printf("%d\n", i);
//                                }
```

La sintaxis del `for` tiene 3 partes separadas por punto y coma:

```c
for (inicialización; condición; actualización) {
    // cuerpo
}
```

1. **Inicialización**: Se ejecuta UNA vez antes de empezar (`int i = 0`).
2. **Condición**: Se verifica ANTES de cada iteración. Si es falsa, el bucle termina (`i < 5`).
3. **Actualización**: Se ejecuta AL FINAL de cada iteración (`i++`).

Equivalencia mental:
```c
int i = 0;          // inicialización
while (i < 5) {     // condición
    printf("%d\n", i);
    i++;            // actualización
}
```

## `while`: Cuando no sabes cuántas veces repetir

Se repite **mientras** la condición sea verdadera. Si la condición es falsa desde el inicio, el cuerpo **nunca se ejecuta**:

```c
int intentos = 0;
while (intentos < 3) {
    printf("Intento %d\n", intentos);
    intentos++;
}
```

Uso típico: bucles de entrada (pedir datos hasta que sean válidos), bucles de juego, leer archivos hasta el final.

## `do-while`: Ejecutar al menos una vez

La condición se verifica **después** de ejecutar el cuerpo, por lo que el cuerpo se ejecuta **mínimo una vez**:

```c
int opcion;
do {
    printf("Menú: 1) Jugar  2) Salir\n");
    printf("Elige: ");
    scanf("%d", &opcion);
} while (opcion != 2);  // Nota el punto y coma al final
```

Es perfecto para menús: quieres mostrar el menú al menos una vez antes de verificar si el usuario quiere salir.

## `break` y `continue`

- **`break`**: Sale del bucle **inmediatamente**, sin importar la condición.
- **`continue`**: Salta al **inicio** de la siguiente iteración, sin ejecutar el resto del cuerpo.

```c
for (int i = 0; i < 10; i++) {
    if (i == 3) continue;  // Salta el 3
    if (i == 7) break;     // Sale del bucle en el 7
    printf("%d ", i);       // Imprime: 0 1 2 4 5 6
}
```

Funcionan igual que en Python.

## Bucles infinitos

Un bucle sin condición de salida (o con condición siempre verdadera):

```c
while (1) {           // Bucle infinito clásico
    // Hacer cosas...
    if (terminar) break;  // Salir manualmente
}

for (;;) {            // Otra forma de bucle infinito
    // ...
}
```

Son comunes en servidores, loops de juego y loops de renderizado de GPU.
