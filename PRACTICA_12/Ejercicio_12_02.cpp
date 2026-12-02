// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 2

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int contarPalabras() {
    ifstream archivo("texto.txt");
    string palabra;
    int contador = 0;

    if (!archivo) {
        return -1;
    }

    while (archivo >> palabra) {
        contador++;
    }

    archivo.close();

    return contador;
}

int main() {
    int total = contarPalabras();

    if (total == -1) {
        cout << "No se pudo abrir texto.txt";
    } else {
        cout << "Cantidad de palabras: " << total << endl;
    }

    return 0;
}