// RETO 02: Crear un CMakeLists.txt desde cero
// Enunciado: Tienes un proyecto con src/ e include/.
// Crea un CMakeLists.txt que lo compile correctamente.
//
// REQUISITOS:
// - cmake_minimum_required (VERSION 3.10)
// - project(Conversor C)
// - set CMAKE_C_STANDARD a 11
// - add_executable con todos los .c de src/
// - target_include_directories apuntando a include/
// - target_compile_options con -Wall -Wextra
// - target_link_libraries con m (para math)
//
// COMPILAR:
//   cmake -B build
//   cmake --build build
//   ./build/Conversor
//
// BONUS: Agregar target_compile_definitions con APP_VERSION="1.0"

#include <stdio.h>
#include "conversor.h"

int main() {
  printf("=== Conversor de Unidades ===\n\n");

  float temp_c = 100.0f;
  printf("%.1f C = %.1f F\n", temp_c, celsius_a_fahrenheit(temp_c));
  printf("%.1f F = %.1f C\n", 212.0f, fahrenheit_a_celsius(212.0f));

  float km = 42.195f;
  printf("%.3f km = %.3f mi\n", km, km_a_millas(km));
  printf("%.3f mi = %.3f km\n", 26.219f, millas_a_km(26.219f));

  float kg = 70.0f;
  printf("%.1f kg = %.1f lb\n", kg, kg_a_libras(kg));

  return 0;
}
