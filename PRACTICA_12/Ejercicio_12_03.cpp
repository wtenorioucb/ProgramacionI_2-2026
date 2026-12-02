// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 3

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Estudiante {
    string nombre;
    int edad;
    double promedio;
};

void registrarEstudiantes(int n) {
    ofstream archivo("estudiantes.txt");

    for (int i = 0; i < n; i++) {
        Estudiante e;

        cout << "\nNombre: ";
        getline(cin >> ws, e.nombre);

        cout << "Edad: ";
        cin >> e.edad;

        cout << "Promedio: ";
        cin >> e.promedio;

        archivo << e.nombre << endl;
        archivo << e.edad << endl;
        archivo << e.promedio << endl;
    }

    archivo.close();
}

void mostrarEstudiantes() {
    ifstream archivo("estudiantes.txt");
    Estudiante e;

    while (getline(archivo, e.nombre)) {
        if (!(archivo >> e.edad >> e.promedio))
            break;

        archivo.ignore(10000, '\n');

        cout << "\nNombre: " << e.nombre << endl;
        cout << "Edad: " << e.edad << endl;
        cout << "Promedio: " << e.promedio << endl;
    }

    archivo.close();
}

int main() {
    int n;

    cout << "Cantidad de estudiantes: ";
    cin >> n;

    if (n <= 0) return 0;

    registrarEstudiantes(n);
    mostrarEstudiantes();

    return 0;
}