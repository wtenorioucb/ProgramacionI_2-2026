// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 7

#include <iostream>
using namespace std;

int Q(int n) {
    if (n == 1) {
        return 1;
    }

    return n * n + Q(n - 1);
}

int main() {
    int n;

    cout << "Ingrese un numero entero positivo: ";
    cin >> n;

    if (n <= 0) {
        cout << "El numero debe ser positivo." << endl;
    } else {
        cout << "Q(" << n << ") = " << Q(n) << endl;
    }

    return 0;
}