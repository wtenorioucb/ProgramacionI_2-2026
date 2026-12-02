// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 4

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int buscarTexto(string busqueda) {
    ifstream archivo("datos.txt");

    if (!archivo)
        return -1;

    string contenido, linea;

    while (getline(archivo, linea)) {
        contenido += linea + "\n";
    }

    int contador = 0;
    int posicion = 0;

    while ((posicion = contenido.find(busqueda, posicion))
           != string::npos) {
        contador++;
        posicion += busqueda.length();
    }

    archivo.close();

    return contador;
}

int main() {
    string busqueda;

    cout << "Ingrese palabra o frase a buscar: ";
    getline(cin, busqueda);

    if (busqueda.empty()) return 0;

    int resultado = buscarTexto(busqueda);

    if (resultado == -1)
        cout << "No se pudo abrir datos.txt";
    else
        cout << "Aparece " << resultado << " veces." << endl;

    return 0;
}