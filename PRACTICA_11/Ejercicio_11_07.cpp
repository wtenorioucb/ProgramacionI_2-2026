// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Producto {
    string nombre;
    string codigo;
    double precio;
};

void ingresarProductos(vector<Producto> &v, int n) {
    for (int i = 0; i < n; i++) {
        Producto p;

        cout << "\nNombre: ";
        getline(cin >> ws, p.nombre);

        cout << "Codigo: ";
        getline(cin, p.codigo);

        cout << "Precio: ";
        cin >> p.precio;

        v.push_back(p);
    }
}

void analizarInventario(vector<Producto> v) {
    int mayor = 0, menor = 0;

    for (int i = 1; i < v.size(); i++) {
        if (v[i].precio > v[mayor].precio)
            mayor = i;

        if (v[i].precio < v[menor].precio)
            menor = i;
    }

    cout << "\nProducto mas caro: ";
    cout << v[mayor].nombre << " - " << v[mayor].precio << endl;

    cout << "Producto mas barato: ";
    cout << v[menor].nombre << " - " << v[menor].precio << endl;
}

int main() {
    int n;
    vector<Producto> productos;

    cout << "Cantidad de productos: ";
    cin >> n;

    if (n <= 0) return 0;

    ingresarProductos(productos, n);
    analizarInventario(productos);

    return 0;
}