// Materia: Programacion I, Paralelo 4
// Carrera: Ingenieria Mecatronica
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
// Numero de ejercicio: 4

#include <iostream>
using namespace std;

int MCD(int a, int b) {
    if (b == 0) {
        return a;
    }

    return MCD(b, a % b);
}

int main() {
    int a, b;

    cout << "Ingrese el primer numero: ";
    cin >> a;

    cout << "Ingrese el segundo numero: ";
    cin >> b;

    if (a == 0 && b == 0) {
        cout << "El MCD no esta definido." << endl;
    } else {
        if (a < 0) a = -a;
        if (b < 0) b = -b;

        cout << "El MCD es: " << MCD(a, b) << endl;
    }

    return 0;
}