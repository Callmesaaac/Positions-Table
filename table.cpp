#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados = 0;
    int ganados = 0;
    int empatados = 0;
    int perdidos = 0;
    int golesFavor = 0;
    int golesContra = 0;

    int puntos() const {
        return ganados * 3 + empatados;
    }

    int diferenciaGoles() const {
        return golesFavor - golesContra;
    }
};

int main() {
    int n;
    cout << "Ingrese la cantidad de equipos: ";
    cin >> n;

    vector<Equipo> tabla(n);


    for (int i = 0; i < n; i++) {
        cout << "Nombre del equipo " << i + 1 << ": ";
        cin >> tabla[i].nombre;
    }

    int partidos;
    cout << "\nIngrese la cantidad de partidos jugados en total: ";
    cin >> partidos;

    
    for (int i = 0; i < partidos; i++) {
        string e1, e2;
        int g1, g2;
        cout << "\nPartido " << i + 1 << " (Formato: Equipo1 Equipo2 Goles1 Goles2): ";
        cin >> e1 >> e2 >> g1 >> g2;

        int idx1 = -1, idx2 = -1;
        for (int j = 0; j < n; j++) {
            if (tabla[j].nombre == e1) idx1 = j;
            if (tabla[j].nombre == e2) idx2 = j;
        }

        if (idx1 == -1 || idx2 == -1) {
            cout << "Error: Uno de los equipos no existe.\n";
            i--;
            continue;
        }

        tabla[idx1].partidosJugados++;
        tabla[idx2].partidosJugados++;

        tabla[idx1].golesFavor += g1;
        tabla[idx1].golesContra += g2;
        tabla[idx2].golesFavor += g2;
        tabla[idx2].golesContra += g1;

        if (g1 > g2) {
            tabla[idx1].ganados++;
            tabla[idx2].perdidos++;
        } else if (g1 < g2) {
            tabla[idx2].ganados++;
            tabla[idx1].perdidos++;
        } else {
            tabla[idx1].empatados++;
            tabla[idx2].empatados++;
        }
    }

   
    sort(tabla.begin(), tabla.end(), [](const Equipo& a, const Equipo& b) {
        if (a.puntos() != b.puntos()) return a.puntos() > b.puntos();
        return a.diferenciaGoles() > b.diferenciaGoles();
    });

   
    cout << "\n===== TABLA DE POSICIONES =====\n";
    cout << left << setw(12) << "Equipo" << setw(5) << "PJ" << setw(5) << "G" << setw(5) << "E" << setw(5) << "P" << setw(6) << "+GF" << setw(6) << "-GC" << setw(6) << "DG" << "Pts" << endl;

    for (auto &e : tabla) {
        cout << left << setw(12) << e.nombre
             << setw(5) << e.partidosJugados
             << setw(5) << e.ganados
             << setw(5) << e.empatados
             << setw(5) << e.perdidos
             << setw(6) << e.golesFavor
             << setw(6) << e.golesContra
             << setw(6) << e.diferenciaGoles()
             << e.puntos() << endl;
    }

    return 0;
}
