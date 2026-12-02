// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 1

#include <iostream>
using namespace std;

int sumaDigitos(int n) {
    if (n == 0) {
        return 0;
    }

    return n % 10 + sumaDigitos(n / 10);
}

int main() {
    int n;

    cout << "Ingrese un numero entero positivo: ";
    cin >> n;

    if (n < 0) {
        cout << "Ingrese un numero positivo." << endl;
    } else {
        cout << "La suma de sus digitos es: " << sumaDigitos(n) << endl;
    }

    return 0;
}