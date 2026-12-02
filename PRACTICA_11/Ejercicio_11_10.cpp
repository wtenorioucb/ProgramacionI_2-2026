// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados;
    int victorias;
    int puntosTotales;
};

void registrarEquipos(vector<Equipo> &v, int n) {
    for (int i = 0; i < n; i++) {
        Equipo e;

        cout << "Nombre del equipo: ";
        getline(cin >> ws, e.nombre);

        e.partidosJugados = 0;
        e.victorias = 0;
        e.puntosTotales = 0;

        v.push_back(e);
    }
}

void simularPartido(vector<Equipo> &v) {
    if (v.size() < 2) return;

    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<int> elegir(0, v.size() - 1);

    int a = elegir(gen);
    int b = elegir(gen);

    while (a == b)
        b = elegir(gen);

    int ganador = elegir(gen) % 2 == 0 ? a : b;
    int perdedor = (ganador == a) ? b : a;

    v[a].partidosJugados++;
    v[b].partidosJugados++;

    v[ganador].victorias++;
    v[ganador].puntosTotales += 3;

    cout << "\nGanador: " << v[ganador].nombre << endl;
    cout << "Perdedor: " << v[perdedor].nombre << endl;
}

void clasificarEquipos(vector<Equipo> &v) {
    sort(v.begin(), v.end(),
         [](Equipo a, Equipo b) {
             return a.puntosTotales > b.puntosTotales;
         });
}

void mostrarTabla(vector<Equipo> v) {
    cout << "\nPOSICION | EQUIPO | JUGADOS | VICTORIAS | PUNTOS\n";

    for (int i = 0; i < v.size(); i++) {
        cout << i + 1 << " | ";
        cout << v[i].nombre << " | ";
        cout << v[i].partidosJugados << " | ";
        cout << v[i].victorias << " | ";
        cout << v[i].puntosTotales << endl;
    }
}

int main() {
    int n, partidos;
    vector<Equipo> equipos;

    cout << "Cantidad de equipos: ";
    cin >> n;

    if (n < 2) return 0;

    registrarEquipos(equipos, n);

    cout << "Cantidad de partidos a simular: ";
    cin >> partidos;

    for (int i = 0; i < partidos; i++)
        simularPartido(equipos);

    clasificarEquipos(equipos);
    mostrarTabla(equipos);

    return 0;
}