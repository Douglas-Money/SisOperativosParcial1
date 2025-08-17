#include "analiticas.h"
#include <iostream>
#include <unordered_map>
#include <map>
#include <vector>
#include <algorithm>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

namespace {
// ---------- Utilidades de fecha/edad ----------
bool parseFecha(const string& s, int& d, int& m, int& y) {
    d = 1; m = 1; y = 1970;
    // Normaliza separadores a '/'
    string t = s;
    for (char& c : t) if (c == '-') c = '/';
    char sep1 = '/', sep2 = '/';
    istringstream iss(t);
    if (iss >> d >> sep1 >> m >> sep2 >> y && sep1 == '/' && sep2 == '/') {
        if (m < 1 || m > 12) m = 1;
        if (d < 1 || d > 31) d = 1;
        return true;
    }
    return false; // se deja 1/1/1970 por defecto
}

int edadActual(const string& nacimiento) {
    int dn, mn, yn;
    parseFecha(nacimiento, dn, mn, yn);

    time_t t = time(nullptr);
    tm* now = localtime(&t);
    int y = now->tm_year + 1900;
    int m = now->tm_mon + 1;
    int d = now->tm_mday;

    int edad = y - yn;
    if (m < mn || (m == mn && d < dn)) --edad;
    return edad;
}

// “Más viejo” = fecha de nacimiento más antigua (menor y, luego m, luego d)
bool esMasViejo(const string& fa, const string& fb) {
    int da, ma, ya; parseFecha(fa, da, ma, ya);
    int db, mb, yb; parseFecha(fb, db, mb, yb);
    if (ya != yb) return ya < yb;
    if (ma != mb) return ma < mb;
    return da < db;
}

// Declarante: patrimonio - deudas
inline bool esDeclarante(const persona& p) {
    return (p.getPatrimonio() - p.getDeudas()) > 0.0;
}
} // namespace


// 1) Persona más longeva por ciudad
void masViejaPorCiudad(const vector<persona>& personas) {
    unordered_map<string, size_t> idx;     // ciudad -> índice de la más longeva
    unordered_map<string, string> fn; // ciudad -> fecha más antigua

    for (size_t i = 0; i < personas.size(); ++i) {
        const auto& p = personas[i];
        const string& c = p.getCiudad();
        const string& f = p.getFechaNacimiento();

        if (!idx.count(c) || esMasViejo(f, fn[c])) {
            idx[c] = i;
            fn[c] = f;
        }
    }

    cout << "\n=== Persona más longeva por ciudad ===\n";
    for (const auto& kv : idx) {
        const string& ciudad = kv.first;
        const persona& p = personas[kv.second];
        cout << ciudad << " -> ";
        p.mostrarResumen();
        cout << " | Edad: " << edadActual(p.getFechaNacimiento()) << "\n";
    }
}

// 2a) Persona con más patrimonio por ciudad
void masPatrimonioPorCiudad(const vector<persona>& personas) {
    unordered_map<string, size_t> idx;
    unordered_map<string, double> maxPat;

    for (size_t i = 0; i < personas.size(); ++i) {
        const auto& p = personas[i];
        const string& c = p.getCiudad();
        double patr = p.getPatrimonio();
        if (!maxPat.count(c) || patr > maxPat[c]) {
            maxPat[c] = patr;
            idx[c] = i;
        }
    }

    cout << "\n=== Mayor patrimonio por ciudad ===\n";
    for (const auto& kv : idx) {
        const string& ciudad = kv.first;
        const persona& p = personas[kv.second];
        cout << ciudad << " -> ";
        p.mostrarResumen();
        cout << "\n";
    }
}

// 2b) Persona con más patrimonio por ciudad **y** grupo A/B/C
void masPatrimonioPorCiudadGrupo(const vector<persona>& personas) {
    // clave compuesta como "ciudad|grupo"
    unordered_map<string, size_t> idx;
    unordered_map<string, double> maxPat;

    for (size_t i = 0; i < personas.size(); ++i) {
        const auto& p = personas[i];
        const string& c = p.getCiudad();
        const string g = p.getGrupo();
        const string k = c + "|" + g;
        double patr = p.getPatrimonio();
        if (!maxPat.count(k) || patr > maxPat[k]) {
            maxPat[k] = patr;
            idx[k] = i;
        }
    }

    cout << "\n=== Mayor patrimonio por ciudad y grupo (A/B/C) ===\n";
    // Ordenar por ciudad de forma estable
    map<string, vector<string>> porCiudad;
    for (const auto& kv : idx) {
        const string& k = kv.first; // "ciudad|G"
        const size_t pos = k.rfind('|');
        const string ciudad = k.substr(0, pos);
        const string grupo  = k.substr(pos + 1);
        porCiudad[ciudad].push_back(grupo);
    }

    for (const auto& kv : porCiudad) {
        const string& ciudad = kv.first;
        cout << "\nCiudad: " << ciudad << "\n";
        for (const string& g : kv.second) {
            const string k = ciudad + "|" + g;
            const persona& p = personas[idx[k]];
            cout << "  Grupo " << g << " -> ";
            p.mostrarResumen();
            cout << "\n";
        }
    }
}

// 3) Conteo por grupo A/B/C
void contarPorGrupo(const vector<persona>& personas) {
    long A = 0, B = 0, C = 0;
    for (const auto& p : personas) {
        const string g = p.getGrupo();
        if (g == "A") ++A;
        else if (g == "B") ++B;
        else ++C;
    }
    cout << "\n=== Conteo por grupo A/B/C ===\n";
    cout << "A: " << A << "\n";
    cout << "B: " << B << "\n";
    cout << "C: " << C << "\n";
}

// 4) Edad promedio por ciudad
void edadPromedioPorCiudad(const vector<persona>& personas) {
    unordered_map<string, long long> sum;
    unordered_map<string, long long> cnt;

    for (const auto& p : personas) {
        const string& c = p.getCiudad();
        sum[c] += edadActual(p.getFechaNacimiento());
        cnt[c] += 1;
    }

    cout << "\n=== Edad promedio por ciudad ===\n";
    for (const auto& kv : cnt) {
        const string& ciudad = kv.first;
        const double promedio = cnt.at(ciudad)
            ? static_cast<double>(sum.at(ciudad)) / static_cast<double>(cnt.at(ciudad))
            : 0.0;
        cout << ciudad << " -> " << fixed << setprecision(2) << promedio << "\n";
    }
}

// 5) Top 5 ciudades con más declarantes (criterio neto >= UMBRAL_DECLARANTE)
void topCiudadesDeclarante(const vector<persona>& personas) {
    unordered_map<string, long> cnt;

    for (const auto& p : personas) {
        if (esDeclarante(p)) {
            cnt[p.getCiudad()] += 1;
        }
    }

    vector<pair<string, long>> v(cnt.begin(), cnt.end());
    sort(v.begin(), v.end(), [](const pair<string, long>& a,
                                     const pair<string, long>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    cout << "\n=== Top 5 ciudades con más declarantes (patrimonio > deudas) ===\n";
    if (v.empty()) {
        cout << "(No hay declarantes con el criterio actual)\n";
        return;
    }
    for (size_t i = 0; i < v.size() && i < 5; ++i) {
        cout << (i + 1) << ". " << v[i].first << " -> " << v[i].second << "\n";
    }
}

// 6) Persona con mayor deuda (global)
void masDeudaPais(const vector<persona>& personas) {
    if (personas.empty()) return;
    size_t idx_max = 0;
    double max_deuda = -numeric_limits<double>::infinity();

    for (size_t i = 0; i < personas.size(); ++i) {
        const double d = personas[i].getDeudas();
        if (d > max_deuda) {
            max_deuda = d;
            idx_max = i;
        }
    }
    cout << "\n=== Persona con mayor deuda ===\n";
    personas[idx_max].mostrar();
}