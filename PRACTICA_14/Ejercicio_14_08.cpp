// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 8

#include <iostream>
using namespace std;

void conjeturaUllman(long long n) {
    cout << n << " ";

    if (n == 1) {
        return;
    }

    if (n % 2 == 0) {
        conjeturaUllman(n / 2);
    } else {
        conjeturaUllman(3 * n + 1);
    }
}

int main() {
    long long n;

    cout << "Ingrese un numero entero positivo: ";
    cin >> n;

    if (n <= 0) {
        cout << "Ingrese un numero positivo." << endl;
    } else {
        cout << "Secuencia de Ullman:\n";
        conjeturaUllman(n);
        cout << endl;
    }

    return 0;
}