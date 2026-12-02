// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 7

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

void calcularPromedios() {
    ifstream entrada("calificaciones.txt");
    ofstream salida("promedios.txt");

    if (!entrada || !salida) {
        cout << "Error al abrir los archivos.\n";
        return;
    }

    string linea;

    while (getline(entrada, linea)) {
        string nombre;
        double nota, suma = 0;
        int contador = 0;

        istringstream datos(linea);

        datos >> nombre;

        while (datos >> nota) {
            suma += nota;
            contador++;
        }

        if (contador > 0) {
            double promedio = suma / contador;

            salida << nombre << " " << promedio << endl;
        }
    }

    entrada.close();
    salida.close();

    cout << "Promedios guardados correctamente.\n";
}

int main() {
    calcularPromedios();

    return 0;
}