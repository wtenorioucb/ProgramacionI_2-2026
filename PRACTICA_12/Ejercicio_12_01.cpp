// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void guardarNombres(int n) {
    ofstream archivo("nombres.txt");

    for (int i = 0; i < n; i++) {
        string nombre;

        cout << "Ingrese nombre: ";
        getline(cin >> ws, nombre);

        archivo << nombre << endl;
    }

    archivo.close();
}

void leerNombres() {
    ifstream archivo("nombres.txt");
    string nombre;

    cout << "\nNombres guardados:\n";

    while (getline(archivo, nombre)) {
        cout << nombre << endl;
    }

    archivo.close();
}

int main() {
    int n;

    cout << "Cantidad de nombres: ";
    cin >> n;

    if (n <= 0) return 0;

    guardarNombres(n);
    leerNombres();

    return 0;
}