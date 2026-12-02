// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
#include <random>
using namespace std;

struct Estudiante {
    string nombres;
    int notaFinal;
};

void generarEstudiantes(vector<Estudiante> &v, int n) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> nota(0, 100);

    for (int i = 0; i < n; i++) {
        Estudiante e;

        cout << "Nombre del estudiante: ";
        getline(cin >> ws, e.nombres);

        e.notaFinal = nota(gen);
        v.push_back(e);
    }
}

void mostrarCalificaciones(vector<Estudiante> v) {
    cout << "\n--- APROBADOS ---\n";

    for (int i = 0; i < v.size(); i++) {
        if (v[i].notaFinal >= 60)
            cout << v[i].nombres << " - " << v[i].notaFinal << endl;
    }

    cout << "\n--- REPROBADOS ---\n";

    for (int i = 0; i < v.size(); i++) {
        if (v[i].notaFinal < 60)
            cout << v[i].nombres << " - " << v[i].notaFinal << endl;
    }
}

int main() {
    int n;
    vector<Estudiante> estudiantes;

    cout << "Cantidad de estudiantes: ";
    cin >> n;

    if (n <= 0) return 0;

    generarEstudiantes(estudiantes, n);
    mostrarCalificaciones(estudiantes);

    return 0;
}