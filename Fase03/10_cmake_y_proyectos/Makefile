# Módulo 10: cmake_y_proyectos
# Este módulo usa mini-proyectos con sus propios Makefiles/CMakeLists.
# Este Makefile principal solo verifica la estructura.

EJEMPLO_DIRS = $(wildcard ejemplos/*)
EJERCICIO_DIRS = $(wildcard ejercicios/*)

info:
	@echo "=== Modulo 10: cmake_y_proyectos ==="
	@echo ""
	@echo "Ejemplos (cada uno con su propio Makefile o CMakeLists.txt):"
	@for d in $(EJEMPLO_DIRS); do echo "  $$d"; done
	@echo ""
	@echo "Ejercicios:"
	@for d in $(EJERCICIO_DIRS); do echo "  $$d"; done
	@echo ""
	@echo "Para compilar un ejemplo:"
	@echo "  cd ejemplos/01_makefile_variables && make"
	@echo "  cd ejemplos/06_cmake_basico && cmake -B build && cmake --build build"

clean:
	@for d in $(EJEMPLO_DIRS); do \
		if [ -f "$$d/Makefile" ]; then make -C "$$d" clean 2>/dev/null || true; fi; \
		rm -rf "$$d/build" 2>/dev/null || true; \
	done
	@for d in $(EJERCICIO_DIRS); do \
		if [ -f "$$d/Makefile" ]; then make -C "$$d" clean 2>/dev/null || true; fi; \
		rm -rf "$$d/build" 2>/dev/null || true; \
	done
	@echo "Limpieza completa."

.PHONY: info clean