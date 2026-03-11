# Paso por Referencia con Punteros

## El problema del paso por valor

En el módulo `03_control_de_flujo` vimos que las funciones en C reciben **copias** de los argumentos:

```c
void duplicar(int x) {
    x = x * 2;  // Modifica la COPIA, no el original
}

int main() {
    int n = 5;
    duplicar(n);
    printf("%d\n", n);  // Sigue siendo 5
}
```

En Python, los enteros también se pasan por valor, pero las listas y objetos se pasan por referencia automáticamente. En C, **todo** se pasa por valor, sin excepciones.

## La solución: pasar la dirección

Si en vez de pasar el valor de `n`, pasamos su **dirección**, la función puede ir a esa dirección y modificar el dato original:

```c
void duplicar(int *ptr) {     // Recibe un puntero (una dirección)
    *ptr = *ptr * 2;           // Modifica el valor EN esa dirección
}

int main() {
    int n = 5;
    duplicar(&n);              // Pasamos la DIRECCIÓN de n
    printf("%d\n", n);         // Ahora sí es 10
}
```

## ¿Qué pasa paso a paso?

```
1. main() tiene: n = 5 en dirección 0x1000

2. Llamamos: duplicar(&n)
   → Se copia el VALOR de &n (o sea, 0x1000) al parámetro ptr
   → ptr = 0x1000 (ptr apunta a n)

3. Dentro de duplicar: *ptr = *ptr * 2
   → *ptr lee el valor en 0x1000 → obtiene 5
   → 5 * 2 = 10
   → *ptr = 10 → escribe 10 en la dirección 0x1000
   → ¡n cambió a 10!

4. duplicar retorna. n vale 10.
```

Técnicamente, C sigue usando paso por valor: se copia la dirección. Pero como la función tiene la dirección del dato original, puede modificarlo. Este patrón se llama "paso por referencia simulado".

## El patrón clásico: `scanf`

¿Recuerdas por qué `scanf` necesita `&`?

```c
int edad;
scanf("%d", &edad);  // scanf necesita la DIRECCIÓN para escribir ahí
```

`scanf` es una función que lee un número del teclado y necesita **dónde** guardarlo. Si le pasaras `edad` sin `&`, recibiría una copia del valor de `edad` (que es basura porque no la inicializaste) y no podría escribir de vuelta. Con `&edad`, recibe la dirección y escribe directamente en la variable.

## Patrón: función que devuelve múltiples resultados

En Python puedes devolver una tupla: `return (cociente, resto)`. En C, una función solo puede devolver UN valor. Para "devolver" múltiples resultados, pasas punteros:

```c
void dividir(int a, int b, int *cociente, int *resto) {
    *cociente = a / b;
    *resto = a % b;
}

int main() {
    int q, r;
    dividir(17, 5, &q, &r);
    printf("17 / 5 = %d con resto %d\n", q, r);  // 3 con resto 2
}
```

## Diagrama mental

```
Paso por valor:                 Paso por referencia (punteros):
┌──────────┐                    ┌──────────┐
│ main: n=5│                    │ main: n=5│ ← dirección 0x1000
└────┬─────┘                    └────┬─────┘
     │ copia valor                   │ copia dirección
     ▼                               ▼
┌──────────┐                    ┌──────────────┐
│ func: x=5│                    │ func: ptr=&n │──→ apunta a n
│ x = x*2  │                    │ *ptr = *ptr*2│──→ modifica n
│ x es 10  │                    │ n ahora es 10│
└──────────┘                    └──────────────┘
n sigue siendo 5                n cambió a 10
```
