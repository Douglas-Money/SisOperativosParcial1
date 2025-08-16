#ifndef PERSONA_H
#define PERSONA_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

class persona{
    private:
        string nombre;
        string ciudad;
        string cc;
        string fechaNacimiento;
        double patrimonio;
        double deudas;
        string grupo;
        static string calcularGrupo(const string& cc);
    public:
    // Constructor
    persona(string name, string dire, string cc, string nacimiento, double patr, double deud);

    // Metodos de acceso
    const string& getNombre() const { return nombre; }
    const string& getCiudad() const { return ciudad; }
    const string& getCc() const { return cc; }
    const string& getFechaNacimiento() const { return fechaNacimiento; }
    double getPatrimonio() const { return patrimonio; }
    double getDeudas() const { return deudas; }
    string getGrupo() const { return calcularGrupo(cc); }

    void mostrar() const;
    void mostrarResumen() const;
};
#endif // PERSONA_H