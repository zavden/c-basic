CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_direccion_variable 02_declarar_puntero 03_desreferenciar_puntero 04_modificar_via_puntero 05_punteros_y_tipos 06_punteros_y_funciones 07_intercambio_con_punteros 08_puntero_null 09_puntero_no_inicializado 10_const_y_punteros 11_void_pointer 12_puntero_a_puntero 13_aritmetica_punteros_intro 14_puntero_y_arrays_intro 15_errores_clasicos

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
