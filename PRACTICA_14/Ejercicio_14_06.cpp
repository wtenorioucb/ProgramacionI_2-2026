// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 6

#include <iostream>
#include <vector>
using namespace std;

bool vectoresIguales(vector<int> v1, vector<int> v2, int n, int i) {
    if (i == n) {
        return true;
    }

    if (v1[i] != v2[i]) {
        return false;
    }

    return vectoresIguales(v1, v2, n, i + 1);
}

int main() {
    int n1, n2;

    cout << "Ingrese la cantidad de elementos del primer vector: ";
    cin >> n1;

    cout << "Ingrese la cantidad de elementos del segundo vector: ";
    cin >> n2;

    if (n1 < 0 || n2 < 0) {
        cout << "Cantidad no valida." << endl;
        return 0;
    }

    vector<int> v1(n1);
    vector<int> v2(n2);

    cout << "\nIngrese los elementos del primer vector:\n";

    for (int i = 0; i < n1; i++) {
        cin >> v1[i];
    }

    cout << "\nIngrese los elementos del segundo vector:\n";

    for (int i = 0; i < n2; i++) {
        cin >> v2[i];
    }

    if (n1 == n2 && vectoresIguales(v1, v2, n1, 0)) {
        cout << "Los vectores son iguales." << endl;
    } else {
        cout << "Los vectores son diferentes." << endl;
    }

    return 0;
}