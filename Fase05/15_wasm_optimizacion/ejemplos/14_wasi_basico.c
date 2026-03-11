#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// WASI: ejecutar Wasm fuera del navegador.
//
// Compilar para WASI (con Emscripten):
//   emcc 14_wasi_basico.c -o build/14_wasi.wasm -s STANDALONE_WASM
//
// Ejecutar con wasmtime:
//   wasmtime build/14_wasi.wasm
//
// Ejecutar con wasmer:
//   wasmer build/14_wasi.wasm
//
// También compila con gcc nativo:
//   gcc -Wall -std=c11 14_wasi_basico.c -o 14_nativo
//   ./14_nativo
//
// El mismo código funciona en:
//   1. Terminal nativa (gcc)
//   2. Navegador web (emcc -o .html)
//   3. Runtime WASI (emcc -s STANDALONE_WASM + wasmtime)

void imprimir_info() {
  printf("=== WASI: Wasm fuera del navegador ===\n\n");

#ifdef __EMSCRIPTEN__
  printf("Compilado con: Emscripten\n");
#elif defined(__wasi__)
  printf("Compilado con: wasi-sdk\n");
#else
  printf("Compilado con: gcc/clang nativo\n");
#endif

  printf("sizeof(void*) = %zu\n", sizeof(void *));
  printf("sizeof(int) = %zu\n", sizeof(int));
  printf("sizeof(long) = %zu\n\n", sizeof(long));
}

// Cifrado César simple
void cifrar(char *salida, const char *entrada, int desplazamiento) {
  for (int i = 0; entrada[i] != '\0'; i++) {
    char c = entrada[i];
    if (c >= 'A' && c <= 'Z') {
      salida[i] = 'A' + (c - 'A' + desplazamiento) % 26;
    } else if (c >= 'a' && c <= 'z') {
      salida[i] = 'a' + (c - 'a' + desplazamiento) % 26;
    } else {
      salida[i] = c;
    }
  }
  salida[strlen(entrada)] = '\0';
}

int main() {
  imprimir_info();

  // Demostrar funcionalidad que funciona en todos los targets
  printf("--- Cifrado Cesar ---\n");
  const char *mensajes[] = {
    "Hola Mundo",
    "WebAssembly es genial",
    "WASI permite ejecutar Wasm en servidores",
  };

  for (int i = 0; i < 3; i++) {
    char cifrado[200], descifrado[200];
    cifrar(cifrado, mensajes[i], 13);   // ROT13
    cifrar(descifrado, cifrado, 13);     // ROT13 de nuevo = original

    printf("  Original:    \"%s\"\n", mensajes[i]);
    printf("  Cifrado:     \"%s\"\n", cifrado);
    printf("  Descifrado:  \"%s\"\n\n", descifrado);
  }

  // Memoria dinámica (funciona en todos los targets)
  printf("--- Memoria dinamica ---\n");
  int n = 10;
  int *arr = malloc((size_t)n * sizeof(int));
  if (arr != NULL) {
    for (int i = 0; i < n; i++) arr[i] = i * i;
    printf("  Cuadrados: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    free(arr);
  }

  printf("\nEste programa funciona con gcc, emcc y wasmtime.\n");
  return 0;
}
