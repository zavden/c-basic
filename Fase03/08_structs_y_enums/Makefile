CC=gcc
CFLAGS=-Wall -Wextra -std=c11
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_struct_declaracion 02_struct_inicializar 03_struct_acceso_campos 04_typedef_struct 05_enum_basico 06_enum_maquina_estados 07_puntero_a_struct 08_struct_en_funcion 09_array_de_structs 10_struct_anidada 11_designated_initializers 12_struct_y_malloc 13_lista_dinamica_structs 14_struct_con_string 15_mini_inventario

EJERCICIOS=01_punto_2d 02_estudiante 03_maquina_estados 04_agenda_contactos 05_descriptor_simulado

EJEMPLO_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS))
EJERCICIO_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS))

all: $(EJEMPLO_BINS) $(EJERCICIO_BINS)

$(EJEMPLOS_DIR)/%: $(EJEMPLOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@ -lm

$(EJERCICIOS_DIR)/%: $(EJERCICIOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@ -lm

clean:
	rm -f $(EJEMPLO_BINS) $(EJERCICIO_BINS)