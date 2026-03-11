CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_if_else 02_if_anidado 03_operador_ternario 04_switch_basico 05_switch_fallthrough 06_bucle_for 07_bucle_while 08_bucle_do_while 09_break_continue 10_crear_funcion 11_pasar_argumentos 12_retorno_funciones 13_prototipos 14_macros_define 15_include_guards

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
