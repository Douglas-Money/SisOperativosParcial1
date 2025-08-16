#include "generador.h"
#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()
#include <random>    // mt19937, uniform_real_distribution
#include <vector>
#include <algorithm> // find_if

using namespace std;
// Bases de datos para generación realista
static bool __seeded = [](){ srand(static_cast<unsigned>(time(nullptr))); return true; }();
// Nombres femeninos comunes en Colombia
const vector<string> nombresFemeninos = {
    "María", "Luisa", "Carmen", "Ana", "Sofía", "Isabel", "Laura", "Andrea", "Paula", "Valentina",
    "Camila", "Daniela", "Carolina", "Fernanda", "Gabriela", "Patricia", "Claudia", "Diana", "Lucía", "Ximena"
};

// Nombres masculinos comunes en Colombia
const vector<string> nombresMasculinos = {
    "Juan", "Carlos", "José", "James", "Andrés", "Miguel", "Luis", "Pedro", "Alejandro", "Ricardo",
    "Felipe", "David", "Jorge", "Santiago", "Daniel", "Fernando", "Diego", "Rafael", "Martín", "Óscar",
    "Edison", "Nestor", "Gertridis"
};

// Apellidos comunes en Colombia
const vector<string> apellidos = {
    "Gómez", "Rodríguez", "Martínez", "López", "García", "Pérez", "González", "Sánchez", "Ramírez", "Torres",
    "Díaz", "Vargas", "Castro", "Ruiz", "Álvarez", "Romero", "Suárez", "Rojas", "Moreno", "Muñoz", "Valencia",
};

// Principales ciudades colombianas
const vector<string> ciudadesColombia = {
    "Bogotá", "Medellín", "Cali", "Barranquilla", "Cartagena", "Bucaramanga", "Pereira", "Santa Marta", "Cúcuta", "Ibagué",
    "Manizales", "Pasto", "Neiva", "Villavicencio", "Armenia", "Sincelejo", "Valledupar", "Montería", "Popayán", "Tunja"
};

/** Implementación de generarFechaNacimiento. */
string generarFechaNacimiento() {
    int dia = 1 + rand() % 28;       // Día: 1 a 28 (evita problemas con meses)
    int mes = 1 + rand() % 12;        // Mes: 1 a 12
    int anio = 1960 + rand() % 50;    // Año: 1960 a 2009
    return to_string(dia) + "/" + to_string(mes) + "/" + to_string(anio);
}
/** Implementación de generarID. */
string generarID() {
    static long contador = 1000000000; // Inicia en 1,000,000,000
    return to_string(contador++); // Convierte a string e incrementa
}

/** Implementación de randomDouble.  */
double randomDouble(double min, double max) {
    static mt19937 generator(time(nullptr)); // Semilla basada en tiempo
    uniform_real_distribution<double> distribution(min, max);
    return distribution(generator);
}

/**
 * Implementación de generarPersona.
 * 
 * POR QUÉ: Crear una persona con datos aleatorios.
 * CÓMO: Seleccionando aleatoriamente de las bases de datos y generando números.
 * PARA QUÉ: Generar datos de prueba.
 */
persona generarPersona() {
    bool esHombre = rand() % 2;

    string nombre = esHombre
        ? nombresMasculinos[rand() % nombresMasculinos.size()]
        : nombresFemeninos[rand() % nombresFemeninos.size()];

    string apellido = apellidos[rand() % apellidos.size()];
    apellido += " ";
    apellido += apellidos[rand() % apellidos.size()];

    string nombreCompleto = nombre + " " + apellido;

    string id     = generarID();
    string ciudad = ciudadesColombia[rand() % ciudadesColombia.size()];
    string fecha  = generarFechaNacimiento();

    double patrimonio = randomDouble(50000000, 2000000000);        // 50m a 2,000M
    double deudas     = randomDouble(0, patrimonio * 0.7);  // hasta 70%

    // ctor: (name, ciudad, cc, nacimiento, patr, deud)
    return persona(nombreCompleto, ciudad, id, fecha, patrimonio, deudas);
}
/** Implementación de generarColeccion. */
vector<persona> generarColeccion(int n) {
    vector<persona> personas;
    personas.reserve(n); // Reserva espacio para n personas (eficiencia)
    
    for (int i = 0; i < n; ++i) {
        personas.push_back(generarPersona());
    }
    
    return personas;
}

/** Implementación de buscarPorID. */
const persona* buscarPorID(const vector<persona>& personas, const string& id) {
    auto it = find_if(personas.begin(), personas.end(),
        [&id](const persona& p) { return p.getCc() == id; });
    return it != personas.end() ? &(*it) : nullptr;
}