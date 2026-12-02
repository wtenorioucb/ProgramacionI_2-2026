// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

struct Paquete {
    string codigoRastreo;
    char direccion[50];
    double pesoKg;
    char estado[20];
};

void entregarPaquete(Paquete &p) {
    strcpy(p.estado, "Entregado");

    cout << "\n--- RECIBO DE ENTREGA ---\n";
    cout << "Codigo: " << p.codigoRastreo << endl;
    cout << "Direccion: " << p.direccion << endl;
    cout << "Peso: " << p.pesoKg << " kg" << endl;
    cout << "Estado: " << p.estado << endl;
}

int main() {
    Paquete p;
    string direccion;

    cout << "Codigo de rastreo: ";
    getline(cin, p.codigoRastreo);

    cout << "Direccion: ";
    getline(cin, direccion);

    strncpy(p.direccion, direccion.c_str(), 49);
    p.direccion[49] = '\0';

    cout << "Peso en kg: ";
    cin >> p.pesoKg;

    strcpy(p.estado, "En Transito");

    entregarPaquete(p);

    cout << "\nBytes de la estructura: ";
    cout << sizeof(Paquete) << endl;

    return 0;
}