// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 6

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void filtrarTemperaturas(double limite) {
    ifstream entrada("temperaturas.txt");
    ofstream salida("altas_temperaturas.txt");

    if (!entrada || !salida) {
        cout << "Error al abrir los archivos.\n";
        return;
    }

    string ciudad;
    double temperatura;

    while (entrada >> ciudad >> temperatura) {
        if (temperatura > limite) {
            salida << ciudad << " " << temperatura << endl;
        }
    }

    entrada.close();
    salida.close();

    cout << "Archivo generado correctamente.\n";
}

int main() {
    double limite;

    cout << "Ingrese temperatura limite: ";
    cin >> limite;

    filtrarTemperaturas(limite);

    return 0;
}