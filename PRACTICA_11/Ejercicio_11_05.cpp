// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Cancion {
    string titulo;
    string artista;
    int duracionSegundos;
};

void ingresarCanciones(vector<Cancion> &canciones, int n) {
    for (int i = 0; i < n; i++) {
        Cancion c;

        cout << "\nTitulo: ";
        getline(cin >> ws, c.titulo);

        cout << "Artista: ";
        getline(cin, c.artista);

        cout << "Duracion en segundos: ";
        cin >> c.duracionSegundos;

        canciones.push_back(c);
    }
}

void calcularDuracion(vector<Cancion> canciones) {
    int total = 0;

    for (int i = 0; i < canciones.size(); i++) {
        total += canciones[i].duracionSegundos;
    }

    cout << "\nDuracion total: ";
    cout << total / 60 << " minutos y ";
    cout << total % 60 << " segundos." << endl;
}

int main() {
    int n;
    vector<Cancion> canciones;

    cout << "Cantidad de canciones: ";
    cin >> n;

    if (n <= 0) return 0;

    ingresarCanciones(canciones, n);
    calcularDuracion(canciones);

    return 0;
}