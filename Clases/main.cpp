#include <iostream>
#include <vector>
#include <limits>
#include <memory>
#include <cstdlib>   // srand
#include <ctime>     // time
#include "persona.h"
#include "generador.h"
#include "monitor.h"

/**
 * Muestra el menú principal de la aplicación.
 */
void mostrarMenu() {
    std::cout << "\n\n=== MENÚ PRINCIPAL ===";
    std::cout << "\n0. Crear nuevo conjunto de datos";
    std::cout << "\n1. Mostrar resumen de todas las personas";
    std::cout << "\n2. Mostrar detalle completo por índice";
    std::cout << "\n3. Buscar persona por ID";
    std::cout << "\n4. Mostrar estadísticas de rendimiento";
    std::cout << "\n5. Exportar estadísticas a CSV";
    std::cout << "\n6. Salir";
    std::cout << "\nSeleccione una opción: ";
}

/**
 * Punto de entrada principal del programa.
 */
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr))); // Semilla aleatoria

    // Puntero inteligente para gestionar la colección de personas
    std::unique_ptr<std::vector<persona>> personas = nullptr;

    Monitor monitor; // Monitor para medir rendimiento

    int opcion;
    do {
        mostrarMenu();
        std::cin >> opcion;

        // Variables locales
        size_t tam = 0;
        int indice;
        std::string idBusqueda;

        // Control de medición (una sola vez por operación)
        std::string op_label;
        bool medir_operacion = false;

        // Iniciar medición de tiempo y memoria para la operación actual
        monitor.iniciar_tiempo();
        long memoria_inicio = monitor.obtener_memoria();

        switch (opcion) {
            case 0: { // Crear nuevo conjunto de datos
                int n;
                std::cout << "\nIngrese el número de personas a generar: ";
                std::cin >> n;

                if (n <= 0) {
                    std::cout << "Error: Debe generar al menos 1 persona\n";
                    break;
                }

                auto nuevasPersonas = generarColeccion(n);
                tam = nuevasPersonas.size();

                // Mover el conjunto al puntero inteligente (propiedad única)
                personas = std::make_unique<std::vector<persona>>(std::move(nuevasPersonas));

                op_label = "Crear datos";
                medir_operacion = true;
                break;
            }

            case 1: { // Mostrar resumen de todas las personas
                if (!personas || personas->empty()) {
                    std::cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                tam = personas->size();
                std::cout << "\n=== RESUMEN DE PERSONAS (" << tam << ") ===\n";
                for (size_t i = 0; i < tam; ++i) {
                    std::cout << i << ". ";
                    (*personas)[i].mostrarResumen();
                    std::cout << "\n";
                }

                op_label = "Mostrar resumen";
                medir_operacion = true;
                break;
            }

            case 2: { // Mostrar detalle por índice
                if (!personas || personas->empty()) {
                    std::cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                tam = personas->size();
                std::cout << "\nIngrese el índice (0-" << tam - 1 << "): ";
                if (std::cin >> indice) {
                    if (indice >= 0 && static_cast<size_t>(indice) < tam) {
                        (*personas)[indice].mostrar();
                    } else {
                        std::cout << "Índice fuera de rango!\n";
                    }
                } else {
                    std::cout << "Entrada inválida!\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                op_label = "Mostrar detalle";
                medir_operacion = true;
                break;
            }

            case 3: { // Buscar por ID
                if (!personas || personas->empty()) {
                    std::cout << "\nNo hay datos disponibles. Use opción 0 primero.\n";
                    break;
                }

                std::cout << "\nIngrese el CC a buscar: ";
                std::cin >> idBusqueda;

                if (const persona* encontrada = buscarPorID(*personas, idBusqueda)) {
                    encontrada->mostrar();
                } else {
                    std::cout << "No se encontró persona con ID " << idBusqueda << "\n";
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

            case 6: // Salir
                std::cout << "Saliendo...\n";
                break;

            default:
                std::cout << "Opción inválida!\n";
        }

        // Medición única por operación (0–3)
        if (medir_operacion) {
            double tiempo = monitor.detener_tiempo();
            long memoria = monitor.obtener_memoria() - memoria_inicio;
            monitor.registrar(op_label, tiempo, memoria);
            monitor.mostrar_estadistica(op_label, tiempo, memoria);

            // Mensaje específico para creación
            if (opcion == 0) {
                std::cout << "Generadas " << tam << " personas en "
                          << tiempo << " ms, Memoria: " << memoria << " KB\n";
            }
        }

    } while (opcion != 6);

    return 0;
}
