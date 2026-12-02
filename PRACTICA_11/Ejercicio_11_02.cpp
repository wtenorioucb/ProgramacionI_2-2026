// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
using namespace std;

struct Cuenta {
    string titular;
    int numeroCuenta;
    double saldo;
};

void depositar(Cuenta &c, double cantidad) {
    if (cantidad > 0) {
        c.saldo += cantidad;
        cout << "Deposito realizado.\n";
    } else {
        cout << "Cantidad no valida.\n";
    }
}

void retirar(Cuenta &c, double cantidad) {
    if (cantidad > 0 && cantidad <= c.saldo) {
        c.saldo -= cantidad;
        cout << "Retiro realizado.\n";
    } else {
        cout << "Saldo insuficiente o cantidad no valida.\n";
    }
}

int main() {
    Cuenta c;
    double deposito, retiro;

    cout << "Titular: ";
    getline(cin, c.titular);

    cout << "Numero de cuenta: ";
    cin >> c.numeroCuenta;

    cout << "Saldo inicial: ";
    cin >> c.saldo;

    cout << "Deposito: ";
    cin >> deposito;

    depositar(c, deposito);

    cout << "Retiro: ";
    cin >> retiro;

    retirar(c, retiro);

    cout << "\nSaldo final: " << c.saldo << endl;

    return 0;
}