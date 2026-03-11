// RETO 03: Guardar y cargar structs en archivo binario
// Enunciado: Crea un sistema que guarde un array de Producto en un archivo
// binario y lo pueda cargar de vuelta. Simula una "base de datos" simple.
//
// REQUISITOS:
// - typedef struct Producto con: id (int), nombre (char[40]), precio (float), stock (int).
// - Función guardar_productos(ruta, productos, n) que escriba el array con fwrite.
//   Primero escribe el número de productos (int), luego el array.
// - Función cargar_productos(ruta, productos, max) que lea con fread.
//   Primero lee el número de productos, luego el array. Retorna cuántos leyó.
// - En main: crear 5 productos, guardarlos, luego cargarlos en otro array
//   y verificar que son idénticos.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// BONUS: Añadir función agregar_producto que abra el archivo existente,
// lea el contador, escriba al final, y actualice el contador.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <string.h>

// TODO: Define el struct Producto

// TODO: Implementa guardar_productos

// TODO: Implementa cargar_productos

int main() {
  // TODO: Crear productos, guardar, cargar, verificar
  return 0;
}
