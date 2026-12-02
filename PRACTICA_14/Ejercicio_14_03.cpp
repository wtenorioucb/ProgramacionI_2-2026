// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 3

#include <iostream>
using namespace std;

int fibonacci(int n) {
    if (n == 0) {
        return 0;
    }

    if (n == 1) {
        return 1;
    }

    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    int n;

    cout << "Ingrese la posicion de Fibonacci: ";
    cin >> n;

    if (n < 0 || n > 45) {
        cout << "Ingrese un numero entre 0 y 45." << endl;
    } else {
        cout << "Fibonacci: " << fibonacci(n) << endl;
    }

    return 0;
}