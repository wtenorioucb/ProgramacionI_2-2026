// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Contacto {
    string nombreCompleto;
    int telefono;
};

void ingresarContactos(vector<Contacto> &v, int n) {
    for (int i = 0; i < n; i++) {
        Contacto c;

        cout << "Nombre: ";
        getline(cin >> ws, c.nombreCompleto);

        cout << "Telefono: ";
        cin >> c.telefono;

        v.push_back(c);
    }
}

void buscarContactos(vector<Contacto> v, string busqueda) {
    bool encontrado = false;

    for (int i = 0; i < v.size(); i++) {
        if (v[i].nombreCompleto.find(busqueda) != string::npos) {
            cout << v[i].nombreCompleto << " - ";
            cout << v[i].telefono << endl;
            encontrado = true;
        }
    }

    if (!encontrado)
        cout << "No se encontraron contactos." << endl;
}

int main() {
    int n;
    string busqueda;
    vector<Contacto> contactos;

    cout << "Cantidad de contactos: ";
    cin >> n;

    if (n <= 0) return 0;

    ingresarContactos(contactos, n);

    cout << "\nNombre a buscar: ";
    getline(cin >> ws, busqueda);

    buscarContactos(contactos, busqueda);

    return 0;
}