// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 5

#include <iostream>
#include <vector>
using namespace std;

int sumaVector(vector<int> v, int n) {
    if (n == 0) {
        return 0;
    }

    return v[n - 1] + sumaVector(v, n - 1);
}

int main() {
    int n;

    cout << "Ingrese la cantidad de elementos: ";
    cin >> n;

    if (n <= 0) {
        cout << "La cantidad debe ser positiva." << endl;
        return 0;
    }

    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        cout << "Ingrese el elemento " << i + 1 << ": ";
        cin >> v[i];
    }

    cout << "La suma de los elementos es: "
         << sumaVector(v, n) << endl;

    return 0;
}