// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct structEstudiante {
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas {
    char ci[10];
    char materia[30];
    int nota;
};

void ingresarEstudiante() {
    structEstudiante e, aux;
    bool existe = false;

    cout << "CI: ";
    cin >> e.ci;
    cin.ignore();

    ifstream archivo("Estudiantes.bin", ios::binary);

    while (archivo.read((char*)&aux, sizeof(aux))) {
        if (strcmp(aux.ci, e.ci) == 0) {
            existe = true;
            break;
        }
    }

    archivo.close();

    if (existe) {
        cout << "El estudiante ya existe.\n";
        return;
    }

    cout << "Nombres: ";
    cin.getline(e.nombres, 30);

    cout << "Apellidos: ";
    cin.getline(e.apellidos, 30);

    ofstream salida("Estudiantes.bin", ios::binary | ios::app);
    salida.write((char*)&e, sizeof(e));
    salida.close();

    cout << "Estudiante registrado correctamente.\n";
}

void ingresarNotas() {
    structNotas n, aux;
    structEstudiante e;
    bool existeEstudiante = false;
    bool existeNota = false;

    cout << "CI del estudiante: ";
    cin >> n.ci;
    cin.ignore();

    ifstream estudiantes("Estudiantes.bin", ios::binary);

    while (estudiantes.read((char*)&e, sizeof(e))) {
        if (strcmp(e.ci, n.ci) == 0) {
            existeEstudiante = true;
            break;
        }
    }

    estudiantes.close();

    if (!existeEstudiante) {
        cout << "El estudiante no existe.\n";
        return;
    }

    cout << "Materia: ";
    cin.getline(n.materia, 30);

    ifstream notas("Notas.bin", ios::binary);

    while (notas.read((char*)&aux, sizeof(aux))) {
        if (strcmp(aux.ci, n.ci) == 0 &&
            strcmp(aux.materia, n.materia) == 0) {
            existeNota = true;
            break;
        }
    }

    notas.close();

    if (existeNota) {
        cout << "La nota de esta materia ya existe.\n";
        return;
    }

    cout << "Nota: ";
    cin >> n.nota;

    if (n.nota < 0 || n.nota > 100) {
        cout << "Nota invalida.\n";
        return;
    }

    ofstream salida("Notas.bin", ios::binary | ios::app);
    salida.write((char*)&n, sizeof(n));
    salida.close();

    cout << "Nota registrada correctamente.\n";
}

void reporte() {
    structEstudiante e;
    structNotas n;
    bool tieneNotas;

    ifstream estudiantes("Estudiantes.bin", ios::binary);

    if (!estudiantes) {
        cout << "No existen estudiantes registrados.\n";
        return;
    }

    while (estudiantes.read((char*)&e, sizeof(e))) {
        cout << "\nCI: " << e.ci;
        cout << "\nNombre: " << e.nombres;
        cout << "\nApellidos: " << e.apellidos;
        cout << "\nNotas:\n";

        tieneNotas = false;

        ifstream notas("Notas.bin", ios::binary);

        while (notas.read((char*)&n, sizeof(n))) {
            if (strcmp(e.ci, n.ci) == 0) {
                cout << n.materia << ": " << n.nota << endl;
                tieneNotas = true;
            }
        }

        notas.close();

        if (!tieneNotas) {
            cout << "Sin notas registradas.\n";
        }

        cout << "-------------------------\n";
    }

    estudiantes.close();
}

int main() {
    int opcion;

    do {
        cout << "\n===== MENU NOTAS UCB =====\n";
        cout << "1. Ingreso de datos estudiantes\n";
        cout << "2. Ingreso de materias y notas\n";
        cout << "3. Reporte de estudiantes y notas\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                ingresarEstudiante();
                break;
            case 2:
                ingresarNotas();
                break;
            case 3:
                reporte();
                break;
            case 4:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion incorrecta.\n";
        }

    } while (opcion != 4);

    return 0;
}