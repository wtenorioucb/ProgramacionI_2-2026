// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 2

#include <iostream>
using namespace std;

double potencia(double a, int n) {
    if (n == 0) {
        return 1;
    }

    if (n < 0) {
        return 1.0 / potencia(a, -n);
    }

    return a * potencia(a, n - 1);
}

int main() {
    double a;
    int n;

    cout << "Ingrese la base: ";
    cin >> a;

    cout << "Ingrese el exponente: ";
    cin >> n;

    if (a == 0 && n < 0) {
        cout << "Operacion no permitida." << endl;
    } else {
        cout << "Resultado: " << potencia(a, n) << endl;
    }

    return 0;
}