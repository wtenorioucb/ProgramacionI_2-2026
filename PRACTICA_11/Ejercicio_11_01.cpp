// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
using namespace std;

struct Jugador {
    string nickname;
    int nivel;
    int experiencia;
};

void mostrarJugador(Jugador j) {
    cout << "Nickname: " << j.nickname << endl;
    cout << "Nivel: " << j.nivel << endl;
    cout << "Experiencia: " << j.experiencia << endl;
}

void agregarExperiencia(Jugador &j, string nickname, int puntos) {
    if (j.nickname == nickname) {
        j.experiencia += puntos;

        if (j.experiencia > 100) {
            j.nivel++;
            j.experiencia = 0;
        }
    }
}

int main() {
    Jugador j;
    int puntos;

    cout << "Nickname: ";
    getline(cin, j.nickname);

    cout << "Nivel: ";
    cin >> j.nivel;

    cout << "Experiencia: ";
    cin >> j.experiencia;

    cout << "\nANTES:\n";
    mostrarJugador(j);

    cout << "\nPuntos a agregar: ";
    cin >> puntos;

    agregarExperiencia(j, j.nickname, puntos);

    cout << "\nDESPUES:\n";
    mostrarJugador(j);

    return 0;
}