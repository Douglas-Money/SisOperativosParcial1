#ifndef GENERADOR_H
#define GENERADOR_H

#include "persona.h"
#include <vector>

using namespace std;
// Funciones para generación de datos aleatorios
// Genera una fecha de nacimiento aleatoria entre 1960 y 2010.
string generarFechaNacimiento();

/** Genera un ID único secuencial. */
string generarID();

/** Genera un número decimal aleatorio en un rango [min, max]. */
double randomDouble(double min, double max);

/** Crea una persona con datos aleatorios. */
persona generarPersona();

/** Genera una colección (vector) de n personas. */
vector<persona> generarColeccion(int n);

/** Busca una persona por ID en un vector de personas. */
const persona* buscarPorID(const vector<persona>& personas, const string& id);

#endif // GENERADOR_H