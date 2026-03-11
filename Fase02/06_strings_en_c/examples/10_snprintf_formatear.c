#include <stdio.h>
#include <string.h>

int main() {
  // snprintf es la navaja suiza de los strings en C.
  // Combina formato + seguridad (siempre respeta el tamaño del buffer).
  // Es como f-strings de Python pero manual.

  char buffer[100];

  // Formatear con distintos tipos
  printf("=== Formatear valores ===\n");

  snprintf(buffer, sizeof(buffer), "Entero: %d", 42);
  printf("%s\n", buffer);

  snprintf(buffer, sizeof(buffer), "Float: %.2f", 3.14159);
  printf("%s\n", buffer);

  snprintf(buffer, sizeof(buffer), "Char: '%c'", 'X');
  printf("%s\n", buffer);

  snprintf(buffer, sizeof(buffer), "Hex: 0x%X", 255);
  printf("%s\n", buffer);

  // Combinar múltiples valores (como f-strings de Python)
  printf("\n=== Combinar valores (como f-strings) ===\n");
  const char *nombre = "Ana";
  int edad = 25;
  double altura = 1.68;

  snprintf(buffer, sizeof(buffer),
           "Nombre: %s, Edad: %d, Altura: %.2f m", nombre, edad, altura);
  printf("%s\n", buffer);

  // Construir rutas de archivos
  printf("\n=== Construir rutas ===\n");
  const char *directorio = "/home/user";
  const char *archivo = "datos.txt";

  snprintf(buffer, sizeof(buffer), "%s/%s", directorio, archivo);
  printf("Ruta: %s\n", buffer);

  // Construir mensajes de log
  printf("\n=== Mensajes de log ===\n");
  for (int i = 1; i <= 3; i++) {
    snprintf(buffer, sizeof(buffer), "[LOG %d] Procesando item %d de %d",
             i, i, 3);
    printf("%s\n", buffer);
  }

  // Detectar truncamiento
  printf("\n=== Detectar truncamiento ===\n");
  char mini[15];
  int necesarios = snprintf(mini, sizeof(mini),
                            "Este texto es demasiado largo para el buffer");
  printf("Buffer: \"%s\"\n", mini);
  printf("snprintf retorno: %d (necesitaba %d+1 bytes)\n", necesarios,
         necesarios);
  printf("Buffer tiene: %zu bytes\n", sizeof(mini));
  if (necesarios >= (int)sizeof(mini)) {
    printf("TRUNCADO! Faltan %d caracteres.\n",
           necesarios - (int)sizeof(mini) + 1);
  }

  // Tabla formateada
  printf("\n=== Tabla formateada ===\n");
  const char *productos[] = {"Manzana", "Pan", "Leche"};
  double precios[] = {1.50, 0.80, 1.20};
  int cantidades[] = {3, 2, 1};

  printf("%-12s %8s %8s %10s\n", "Producto", "Precio", "Cant.", "Total");
  printf("%-12s %8s %8s %10s\n", "--------", "------", "-----", "-----");

  double total_general = 0;
  for (int i = 0; i < 3; i++) {
    double total = precios[i] * cantidades[i];
    total_general += total;
    snprintf(buffer, sizeof(buffer), "%-12s %8.2f %8d %10.2f",
             productos[i], precios[i], cantidades[i], total);
    printf("%s\n", buffer);
  }
  printf("%-12s %8s %8s %10.2f\n", "", "", "TOTAL:", total_general);

  return 0;
}
