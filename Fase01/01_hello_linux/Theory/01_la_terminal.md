# Conociendo la Terminal (CLI) en Linux

Viniendo de Python, es probable que ya hayas usado la terminal para ejecutar cosas como `python script.py`. En C, la terminal será tu entorno de trabajo principal para construir (build) tu proyecto antes siquiera de pensar en ejecutarlo.

## Diferencia principal con Python
*   **Python:** Escribes código -> Corres el intérprete (`python mycode.py`) -> El intérprete lee el código fuente y lo ejecuta instrucción por instrucción.
*   **C:** Escribes código -> Llamas al Compilador (`gcc mycode.c -o myprogram`) -> Se genera un archivo binario nuevo -> Ejecutas el binario (`./myprogram`).

## Comandos indispensables

*   `pwd` (Print Working Directory): Te dice exactamente en qué ruta te encuentras.
*   `ls -la`: Lista todos los archivos (incluyendo los ocultos que empiezan por `.`) y muestra sus permisos, dueños y tamaños.
*   `cd /ruta/hacia/carpeta` (Change Directory): Para moverte. `cd ..` retrocede un nivel.
*   `mkdir nombre_carpeta` (Make Directory): Crea una carpeta nueva.
*   `rm archivo.txt` (Remove): Borra un archivo (¡para siempre! no va a la papelera). `rm -r carpeta/` borra una carpeta entera.
*   `touch archivo.c`: Crea un archivo vacío (o actualiza su fecha de moificación).

## Ejecutar un binario en Linux
Si tienes un ejecutable llamado `programa`, no puedes escribir simplemente `programa` y darle Enter. Linux buscará un comando global con ese nombre (como `ls` o `cd`).
Para ejecutar un archivo local en tu carpeta actual, debes usar `./`:
```bash
./programa
```
El `.` significa "el directorio actual", y la `/` separa la ruta del nombre del archivo.
