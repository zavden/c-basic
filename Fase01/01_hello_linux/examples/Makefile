CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_hola_mundo 02_comentarios 03_printf_basico 04_printf_multiples_lineas 05_caracteres_escape 06_retorno_main 07_errores_sintaxis 08_warnings_compilador 09_flags_gcc 10_preprocesador_E 11_ensamblador_S

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS) *.s *.i *.o a.out output.txt
