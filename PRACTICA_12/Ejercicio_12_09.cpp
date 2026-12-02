// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 9

#include <iostream>
#include <fstream>
using namespace std;

char cifrarCaracter(char letra) {
    if (letra >= 'A' && letra <= 'Z') {
        return 'A' + (letra - 'A' + 3) % 26;
    }

    if (letra >= 'a' && letra <= 'z') {
        return 'a' + (letra - 'a' + 3) % 26;
    }

    return letra;
}

void cifrarArchivo() {
    ifstream entrada("mensaje.txt");
    ofstream salida("mensaje_cifrado.txt");

    if (!entrada || !salida) {
        cout << "Error al abrir los archivos.\n";
        return;
    }

    char letra;

    while (entrada.get(letra)) {
        salida.put(cifrarCaracter(letra));
    }

    entrada.close();
    salida.close();

    cout << "Mensaje cifrado correctamente.\n";
}

int main() {
    cifrarArchivo();

    return 0;
}