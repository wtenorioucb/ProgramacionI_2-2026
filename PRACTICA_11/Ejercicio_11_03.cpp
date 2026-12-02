// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
using namespace std;

struct Tiempo {
    int horas;
    int minutos;
    int segundos;
};

Tiempo sumarTiempos(Tiempo a, Tiempo b) {
    Tiempo resultado;

    resultado.segundos = a.segundos + b.segundos;
    resultado.minutos = a.minutos + b.minutos;

    resultado.minutos += resultado.segundos / 60;
    resultado.segundos %= 60;

    resultado.horas = a.horas + b.horas;
    resultado.horas += resultado.minutos / 60;
    resultado.minutos %= 60;

    return resultado;
}

int main() {
    Tiempo t1, t2, resultado;

    cout << "Ingrese horas, minutos y segundos del primer tiempo: ";
    cin >> t1.horas >> t1.minutos >> t1.segundos;

    cout << "Ingrese horas, minutos y segundos del segundo tiempo: ";
    cin >> t2.horas >> t2.minutos >> t2.segundos;

    resultado = sumarTiempos(t1, t2);

    cout << "\nResultado: ";
    cout << resultado.horas << " horas, ";
    cout << resultado.minutos << " minutos y ";
    cout << resultado.segundos << " segundos." << endl;

    return 0;
}