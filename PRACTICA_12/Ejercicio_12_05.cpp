// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 5

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool actualizarProducto(string nombre, double nuevoPrecio) {
    ifstream archivo("productos.txt");
    ofstream temporal("temporal.txt");

    if (!archivo || !temporal)
        return false;

    string producto;
    double precio;
    bool encontrado = false;

    while (archivo >> producto >> precio) {
        if (producto == nombre) {
            precio = nuevoPrecio;
            encontrado = true;
        }

        temporal << producto << " " << precio << endl;
    }

    archivo.close();
    temporal.close();

    if (encontrado) {
        remove("productos.txt");
        rename("temporal.txt", "productos.txt");
    } else {
        remove("temporal.txt");
    }

    return encontrado;
}

int main() {
    string nombre;
    double precio;

    cout << "Nombre del producto: ";
    cin >> nombre;

    cout << "Nuevo precio: ";
    cin >> precio;

    if (precio < 0) {
        cout << "Precio no valido.\n";
        return 0;
    }

    if (actualizarProducto(nombre, precio))
        cout << "Producto actualizado.\n";
    else
        cout << "Producto no encontrado o archivo inexistente.\n";

    return 0;
}