// Materia: Programacion I, Paralelo 4
// Autor: Canedo Pena Dylan Fabricio
// Fecha creacion: 02/12/2026
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Tarea {
    string descripcion;
    bool completada;
};

void ingresarTareas(vector<Tarea> &v, int n) {
    for (int i = 0; i < n; i++) {
        Tarea t;

        cout << "Descripcion de la tarea: ";
        getline(cin >> ws, t.descripcion);

        t.completada = false;
        v.push_back(t);
    }
}

void mostrarPendientes(vector<Tarea> v) {
    for (int i = 0; i < v.size(); i++) {
        if (!v[i].completada)
            cout << i + 1 << ". " << v[i].descripcion << endl;
    }
}

void completarTarea(vector<Tarea> &v, int indice) {
    if (indice >= 1 && indice <= v.size()) {
        v[indice - 1].completada = true;
        cout << "Tarea completada.\n";
    } else {
        cout << "Indice incorrecto.\n";
    }
}

int main() {
    int n, opcion, indice;
    vector<Tarea> tareas;

    cout << "Cantidad de tareas: ";
    cin >> n;

    if (n <= 0) return 0;

    ingresarTareas(tareas, n);

    do {
        cout << "\n1. Mostrar pendientes";
        cout << "\n2. Completar tarea";
        cout << "\n0. Salir";
        cout << "\nOpcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                mostrarPendientes(tareas);
                break;

            case 2:
                cout << "Numero de tarea: ";
                cin >> indice;
                completarTarea(tareas, indice);
                break;

            case 0:
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opcion incorrecta.\n";
        }

    } while (opcion != 0);

    return 0;
}