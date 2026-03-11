#include <stdio.h>
#include <string.h>

// stdin, stdout y stderr son FILE* globales.
// Son archivos abiertos automáticamente al iniciar el programa.
// Puedes usarlos con fprintf, fgets, fgetc, etc.

int main() {
  printf("=== stdin, stdout, stderr ===\n\n");

  // 1. stdout: salida estándar (lo que ves en la terminal)
  printf("--- 1. stdout ---\n");
  fprintf(stdout, "  fprintf(stdout, ...) es identico a printf(...).\n");
  fputs("  fputs a stdout.\n", stdout);
  fputc('>', stdout);
  fputc(' ', stdout);
  fputs("fputc a stdout.\n", stdout);

  // 2. stderr: salida de error (también va a la terminal)
  printf("\n--- 2. stderr ---\n");
  fprintf(stderr, "  Este mensaje va a stderr.\n");
  fprintf(stderr, "  En la terminal se ve igual que stdout.\n");
  printf("  Pero se pueden separar con redireccion:\n");
  printf("    ./programa > salida.txt 2> errores.txt\n");
  printf("    ./programa > todo.txt 2>&1\n");

  // 3. Diferencia de buffering
  printf("\n--- 3. Buffering ---\n");
  printf("  stdout: line-buffered (escribe al llegar a \\n).\n");
  printf("  stderr: unbuffered (escribe inmediatamente).\n");
  printf("  Archivos: full-buffered (~4KB antes de escribir).\n\n");

  printf("  Esto importa ante un crash:\n");
  printf("  Si el programa muere antes de \\n, stdout pierde datos.\n");
  printf("  stderr siempre llega. Por eso los errores van a stderr.\n");

  // 4. fflush: forzar escritura
  printf("\n--- 4. fflush ---\n");
  printf("  Mensaje sin \\n...");
  fflush(stdout);  // Forzar que aparezca en la terminal
  printf(" aparece gracias a fflush.\n");

  // 5. stdin: entrada estándar
  printf("\n--- 5. stdin ---\n");
  printf("  fgets(buf, sizeof(buf), stdin) == leer del teclado.\n");
  printf("  fgetc(stdin) == leer un caracter del teclado.\n");
  printf("  scanf(...) usa stdin internamente.\n");

  // Leer una línea del usuario
  printf("\n  Escribe algo: ");
  fflush(stdout);
  char linea[100];
  if (fgets(linea, sizeof(linea), stdin) != NULL) {
    linea[strcspn(linea, "\n")] = '\0';
    fprintf(stdout, "  stdout: leiste \"%s\"\n", linea);
    fprintf(stderr, "  stderr: leiste \"%s\"\n", linea);
  }

  // 6. Redirigir stdout a un archivo
  printf("\n--- 6. Redireccion desde la shell ---\n");
  printf("  ./programa              → stdout y stderr a la terminal\n");
  printf("  ./programa > out.txt    → stdout a archivo, stderr a terminal\n");
  printf("  ./programa 2> err.txt   → stderr a archivo, stdout a terminal\n");
  printf("  ./programa > out.txt 2>&1  → todo a out.txt\n");
  printf("  echo input | ./programa → stdin desde pipe\n");
  printf("  ./programa < input.txt  → stdin desde archivo\n");

  // 7. freopen: redirigir desde C
  printf("\n--- 7. freopen (redirigir desde codigo) ---\n");
  printf("  freopen(\"log.txt\", \"w\", stdout); redirige printf a archivo.\n");
  printf("  Util para logging sin cambiar todo el codigo.\n");
  printf("  Pero normalmente es mejor usar fprintf(fp, ...) directamente.\n");

  return 0;
}
