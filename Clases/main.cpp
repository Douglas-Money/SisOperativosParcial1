#include <iostream>
#include <vector>
#include <limits>
#include <memory>
#include <cstdlib>   // srand
#include <ctime>     // time
#include "persona.h"
#include "generador.h"
#include "monitor.h"
#include "analiticas.h"

using namespace std;
/**
 * Muestra el menú principal de la aplicación.
 */
void mostrarMenu() {
    cout << "\n\n=== MENÚ PRINCIPAL ===";
    cout << "\n0. Crear nuevo conjunto de datos";
    cout << "\n1. Mostrar resumen de todas las personas";
    cout << "\n2. Mostrar detalle completo por índice";
    cout << "\n3. Buscar persona por ID";
    cout << "\n4. Mostrar estadísticas de rendimiento";
    cout << "\n5. Exportar estadísticas a CSV";
    cout << "\n6. Análisis avanzado";
    cout << "\n7. Salir";
    cout << "\nSeleccione una opción: ";
}

/**
 * Punto de entrada principal del programa.
 */
int main() {
    srand(static_cast<unsigned>(time(nullptr))); // Semilla aleatoria

    // Puntero inteligente para gestionar la colección de personas
    unique_ptr<vector<persona>> personas = nullptr;

    Monitor monitor; // Monitor para medir rendimiento

    int opcion;
    do {
        mostrarMenu();
        cin >> opcion;

        // Variables locales
        size_t tam = 0;
        int indice;
        string idBusqueda;

        // Control de medición (una sola vez por operación)
        string op_label;
        bool medir_operacion = false;

        // Iniciar medición de tiempo y memoria para la operación actual
        monitor.iniciar_tiempo();
        long memoria_inicio = monitor.obtener_memoria();

        switch (opcion) {
            case 0: { // Crear nuevo conjunto de datos
                int n;
                cout << "\nIngrese el número de personas a generar: ";
                cin >> n;

                if (n <= 0) {
                    cout << "Error: Debe generar al menos 1 persona\n";
                    break;
                }

                auto nuevasPersonas = generarColeccion(n);
                tam = nuevasPersonas.size();

                // Mover el conjunto al puntero inteligente (propiedad única)
                personas = make_unique<vector<persona>>(move(nuevasPersonas));

                op_label = "Crear datos";
                medir_operacion = true;
                break;
            }

            case 1: { // Mostrar resumen de todas las personas
                if (!personas || personas->empty()) {
                    cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                tam = personas->size();
                cout << "\n=== RESUMEN DE PERSONAS (" << tam << ") ===\n";
                for (size_t i = 0; i < tam; ++i) {
                    cout << i << ". ";
                    (*personas)[i].mostrarResumen();
                    cout << "\n";
                }

                op_label = "Mostrar resumen";
                medir_operacion = true;
                break;
            }

            case 2: { // Mostrar detalle por índice
                if (!personas || personas->empty()) {
                    cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                tam = personas->size();
                cout << "\nIngrese el índice (0-" << tam - 1 << "): ";
                if (cin >> indice) {
                    if (indice >= 0 && static_cast<size_t>(indice) < tam) {
                        (*personas)[indice].mostrar();
                    } else {
                        cout << "Índice fuera de rango!\n";
                    }
                } else {
                    cout << "Entrada inválida!\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                op_label = "Mostrar detalle";
                medir_operacion = true;
                break;
            }

            case 3: { // Buscar por ID
                if (!personas || personas->empty()) {
                    cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                cout << "\nIngrese el CC a buscar: ";
                cin >> idBusqueda;

                if (const persona* encontrada = buscarPorID(*personas, idBusqueda)) {
                    encontrada->mostrar();
                } else {
                    cout << "No se encontró persona con ID " << idBusqueda << "\n";
                }

                op_label = "Buscar por ID";
                medir_operacion = true;
                break;
            }

            case 4: // Mostrar estadísticas de rendimiento
                monitor.mostrar_resumen();
                break;

            case 5: // Exportar estadísticas a CSV
                monitor.exportar_csv();
                break;

            case 6: { // Análisis avanzado
                if (!personas || personas->empty()) {
                    cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }
                cout << "\n=== ANÁLISIS AVANZADO ===\n"
                     << "1. Persona mas vieja de cada ciudad\n"
                     << "2. Persona con más patrimonio de cada ciudad y, por ciudad, de cada grupo (A,B,C)\n"
                     << "3. Cantidad de personas en cada grupo de declaración (A,B,C)\n"
                     << "4. Edad promedio de cada ciudad\n"
                     << "5. Top 5 de ciudades con más declarantes de renta\n"
                     << "6. Persona con mayor deuda de todo el pais\n"
                     << "0. Volver\n"
                     << "Seleccione una opción: ";
                int subopcion;
                if(!(cin >> subopcion)) {
                    cout << "Entrada inválida!\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                switch (subopcion)
                {
                case 1:
                    masViejaPorCiudad(*personas);
                    op_label = "Análisis: Mas vieja por ciudad";
                    medir_operacion = true;
                    break;
                
                case 2:
                    masPatrimonioPorCiudad(*personas);
                    masPatrimonioPorCiudadGrupo(*personas);
                    op_label = "Análisis: Mas patrimonio por ciudad y grupo";
                    medir_operacion = true;
                    break;

                case 3:
                    contarPorGrupo(*personas);
                    op_label = "Análisis: Contar por grupo";
                    medir_operacion = true;
                    break;
                
                case 4:
                    edadPromedioPorCiudad(*personas);
                    op_label = "Análisis: Edad promedio por ciudad";
                    medir_operacion = true;
                    break;

                case 5:
                    topCiudadesDeclarante(*personas);
                    op_label = "Análisis: Top ciudades declarante";
                    medir_operacion = true;
                    break;

                case 6:
                    masDeudaPais(*personas);
                    op_label = "Análisis: Mas deuda pais";
                    medir_operacion = true;
                    break;
                
                case 0:
                    cout << "Volviendo al menú principal...\n";
                    break;
                default:
                    break;
                }
                break;
            }
                

            case 7: // Salir
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opción inválida!\n";
        }

        // Medición única por operación (0–3)
        if (medir_operacion) {
            double tiempo = monitor.detener_tiempo();
            long memoria = monitor.obtener_memoria() - memoria_inicio;
            monitor.registrar(op_label, tiempo, memoria);
            monitor.mostrar_estadistica(op_label, tiempo, memoria);

            // Mensaje específico para creación
            if (opcion == 0) {
                cout << "Generadas " << tam << " personas en "
                          << tiempo << " ms, Memoria: " << memoria << " KB\n";
            }
        }

    } while (opcion != 7);

    return 0;
}