# Makefile — Sistema de generación y análisis de datos de personas
# ------------------------------------------------------------
# Autor: Santiago A. Cardenas Laverde & Jennifer Andrea Lopez Gomez
# Versión: 1.0
# ------------------------------------------------------------

#Compilador y flags
CXX := g++
BASE_CXXFLAGS := -Wall -Wextra -pedantic -std=c++17 -MMD -MP
RELEASE_FLAGS := -O2
DEBUG_FLAGS := -O0 -g -DDEBUG
CXXFLAGS := $(BASE_CXXFLAGS) $(RELEASE_FLAGS)

#Fuentes y artefactos
SRC := main.cpp persona.cpp generador.cpp monitor.cpp analiticas.cpp
OBJ := $(SRC:.cpp=.o)
DEP := $(OBJ:.o=.d)
EXEC := programa

#Targets "falsos"
.PHONY: all clean run debug release

#Target por defecto
all: $(EXEC)

#Enlace
$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

#Compilación de cada .cpp -> .o con dependencias automáticas (.d)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

#Modo debug (recompila con símbolos)
debug: CXXFLAGS := $(BASE_CXXFLAGS) $(DEBUG_FLAGS)
debug: clean all

#Modo release (optimizado)
release: CXXFLAGS := $(BASE_CXXFLAGS) $(RELEASE_FLAGS)
release: clean all

#Ejecutar
run: $(EXEC)
	@echo "============================================="
	@echo "  Iniciando ejecución del programa..."
	@echo "============================================="
	@./$(EXEC)
	@echo "============================================="
	@echo "  Ejecución completada"
	@echo "============================================="

#Limpieza
clean:
	rm -f $(OBJ) $(DEP) $(EXEC)
	@echo "Archivos de compilación eliminados"

#Incluir dependencias generadas (-MMD -MP)
-include $(DEP)