#include "persona.h"
#include <iomanip>
#include <utility>
#include <cctype>
 
using namespace std;

string persona::calcularGrupo(const string& doc) {
    int d2 = -1, d1 = -1; //d1=decenas, d2=unidades
    for (auto it = doc.rbegin(); it != doc.rend(); ++it) {
        unsigned char c = static_cast<unsigned char>(*it);
        if (isdigit(c)) {
            if (d2 == -1) d2 = c - '0';
            else { d1 = c - '0'; break; }
        }
    }
    if (d2 == -1) return "A"; //sin dígitos
    if (d1 == -1) d1 = 0;     //un solo dígito -> 0X
    int ultimos = d1 * 10 + d2; //00..99
    if (ultimos <= 39) return "A";
    if (ultimos <= 79) return "B";
    return "C";
}

//Constructor de la clase persona
persona::persona(string name, string dire, string cc, string nacimiento, double patr, double deud)
    : nombre(std::move(name)), 
      ciudad(std::move(dire)), 
      cc(std::move(cc)),
      fechaNacimiento(std::move(nacimiento)), patrimonio(patr), 
      deudas(deud), 
      grupo()
{
    this->grupo = calcularGrupo(cc); // Calcular grupo al crear la persona
}

void persona::mostrar() const {
    cout << "-------------------------------------\n";
    cout << "[" << cc << "] Nombre: " << nombre << "\n";
    cout << "   - Ciudad de nacimiento: " << ciudad << "\n";
    cout << "   - Fecha de nacimiento: " << fechaNacimiento << "\n\n";
    cout << fixed << setprecision(2); // Formato de números
    cout << "   - Patrimonio: $" << patrimonio << "\n";
    cout << "   - Deudas: $" << deudas << "\n";
    cout << "   - Grupo: " << getGrupo() << "\n";
}

void persona::mostrarResumen() const {
    cout << "[" << cc << "] " << nombre
              << " | " << ciudad 
              << " | $" << fixed << setprecision(2) << patrimonio;
}