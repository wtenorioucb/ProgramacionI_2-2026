// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 8

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void contarContenido() {
    ifstream archivo("documento.txt");

    if (!archivo) {
        cout << "No se pudo abrir documento.txt\n";
        return;
    }

    int lineas = 0;
    int palabras = 0;
    int caracteres = 0;

    string linea;

    while (getline(archivo, linea)) {
        lineas++;
        caracteres += linea.length();

        if (!linea.empty()) {
            caracteres++;
        }

        bool dentroPalabra = false;

        for (int i = 0; i < linea.length(); i++) {
            if (linea[i] == ' ' || linea[i] == '\t') {
                dentroPalabra = false;
            } else if (!dentroPalabra) {
                palabras++;
                dentroPalabra = true;
            }
        }
    }

    archivo.close();

    cout << "\nLineas: " << lineas << endl;
    cout << "Palabras: " << palabras << endl;
    cout << "Caracteres: " << caracteres << endl;
}

int main() {
    contarContenido();

    return 0;
}