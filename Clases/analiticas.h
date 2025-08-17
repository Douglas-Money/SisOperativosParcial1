#ifndef ANALITICAS_H
#define ANALITICAS_H

#include <vector>
#include "persona.h"

using namespace std;
// 1. Persona más vieja de cada ciudad
void masViejaPorCiudad(const vector<persona>& personas);

// 2. Persona con más patrimonio de cada ciudad y, por ciudad, de cada grupo (A,B,C)
void masPatrimonioPorCiudad(const vector<persona>& personas);
void masPatrimonioPorCiudadGrupo(const vector<persona>& personas);

// 3. Listar y contar personas por grupo (A,B,C)
void contarPorGrupo(const vector<persona>& personas);

// 4. Edad promedio por ciudad
void edadPromedioPorCiudad(const vector<persona>& personas);

// 5. Ciudades con más declarante de renta
void topCiudadesDeclarante(const vector<persona>& personas);

// 6. Persona con mayor deuda de todo el país
void masDeudaPais(const vector<persona>& personas);

#endif // ANALITICAS_H