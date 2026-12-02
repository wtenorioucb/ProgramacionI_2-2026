// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 4

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Estudiante {
    char ci[10];
    char nombres[30];
    char apellidos[30];
    char materia[30];
    int paralelo;
    float notas[3];
    int cantidadNotas;
};

void adicionarEstudiante() {
    Estudiante e, aux;
    bool existe = false;

    cout << "Carnet de identidad: ";
    cin >> e.ci;

    ifstream archivo("ESTUDIANTES.BIN", ios::binary);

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

    cin.ignore();

    cout << "Nombres: ";
    cin.getline(e.nombres, 30);

    cout << "Apellidos: ";
    cin.getline(e.apellidos, 30);

    cout << "Materia: ";
    cin.getline(e.materia, 30);

    cout << "Paralelo: ";
    cin >> e.paralelo;

    e.cantidadNotas = 0;

    ofstream salida("ESTUDIANTES.BIN", ios::binary | ios::app);
    salida.write((char*)&e, sizeof(e));
    salida.close();

    cout << "Estudiante registrado correctamente.\n";
}

void listadoEstudiantes() {
    Estudiante e;
    float promedioGeneral = 0;
    int cantidadEstudiantes = 0;

    ifstream archivo("ESTUDIANTES.BIN", ios::binary);

    if (!archivo) {
        cout << "No existen estudiantes registrados.\n";
        return;
    }

    cout << "\n========== ESTUDIANTES HABILITADOS ==========\n";

    while (archivo.read((char*)&e, sizeof(e))) {
        cout << "\nCARNET: " << e.ci;
        cout << "\nNOMBRES: " << e.nombres;
        cout << "\nAPELLIDOS: " << e.apellidos;
        cout << "\nMATERIA: " << e.materia;
        cout << "\nPARALELO: " << e.paralelo;

        if (e.cantidadNotas == 3) {
            float total = e.notas[0] * 0.3333 +
                          e.notas[1] * 0.3333 +
                          e.notas[2] * 0.3334;

            cout << "\nNOTA DE HABILITACION: " << total;

            if (e.notas[0] >= 60 &&
                e.notas[1] >= 60 &&
                e.notas[2] >= 60) {

                cout << "\nESTADO: HABILITADO";
            } else {
                cout << "\nESTADO: NO HABILITADO, TIENE UNA NOTA MENOR A 60";
            }

            promedioGeneral += total;
            cantidadEstudiantes++;
        } else {
            cout << "\nNOTAS: Pendientes";
            cout << "\nESTADO: SIN NOTAS COMPLETAS";
        }

        cout << "\n--------------------------------------------\n";
    }

    archivo.close();

    if (cantidadEstudiantes > 0) {
        cout << "\nPROMEDIO GENERAL DE HABILITACION: "
             << promedioGeneral / cantidadEstudiantes << endl;
    } else {
        cout << "\nNo existen notas completas para calcular el promedio.\n";
    }
}

void eliminarEstudiante() {
    Estudiante e;
    char ci[10];
    bool encontrado = false;

    cout << "Carnet del estudiante a eliminar: ";
    cin >> ci;

    ifstream entrada("ESTUDIANTES.BIN", ios::binary);
    ofstream temporal("TEMP.BIN", ios::binary);

    while (entrada.read((char*)&e, sizeof(e))) {
        if (strcmp(e.ci, ci) == 0) {
            encontrado = true;
        } else {
            temporal.write((char*)&e, sizeof(e));
        }
    }

    entrada.close();
    temporal.close();

    if (encontrado) {
        remove("ESTUDIANTES.BIN");
        rename("TEMP.BIN", "ESTUDIANTES.BIN");

        cout << "Estudiante eliminado correctamente.\n";
    } else {
        remove("TEMP.BIN");
        cout << "Estudiante no encontrado.\n";
    }
}

void adicionarNotas() {
    Estudiante e;
    char ci[10];
    bool encontrado = false;

    cout << "Carnet del estudiante: ";
    cin >> ci;

    fstream archivo("ESTUDIANTES.BIN",
                    ios::binary | ios::in | ios::out);

    if (!archivo) {
        cout << "No existe el archivo de estudiantes.\n";
        return;
    }

    while (archivo.read((char*)&e, sizeof(e))) {
        if (strcmp(e.ci, ci) == 0) {
            encontrado = true;

            if (e.cantidadNotas == 3) {
                cout << "El estudiante ya tiene sus notas registradas.\n";
                archivo.close();
                return;
            }

            cout << "\nIngrese las tres notas:\n";

            for (int i = 0; i < 3; i++) {
                do {
                    cout << "Nota " << i + 1 << ": ";
                    cin >> e.notas[i];

                    if (e.notas[i] < 0 || e.notas[i] > 100) {
                        cout << "Nota invalida. Ingrese de 0 a 100.\n";
                    }

                } while (e.notas[i] < 0 || e.notas[i] > 100);
            }

            e.cantidadNotas = 3;

            archivo.seekp(-static_cast<streamoff>(sizeof(e)), ios::cur);
            archivo.write((char*)&e, sizeof(e));

            cout << "Notas registradas correctamente.\n";
            break;
        }
    }

    archivo.close();

    if (!encontrado) {
        cout << "Estudiante no encontrado.\n";
    }
}

int main() {
    int opcion;

    do {
        cout << "\n========== MENU NOTAS UCB ==========\n";
        cout << "1. Adicionar estudiante\n";
        cout << "2. Listado de estudiantes habilitados\n";
        cout << "3. Eliminar estudiante\n";
        cout << "4. Adicionar notas habilitacion\n";
        cout << "5. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                adicionarEstudiante();
                break;

            case 2:
                listadoEstudiantes();
                break;

            case 3:
                eliminarEstudiante();
                break;

            case 4:
                adicionarNotas();
                break;

            case 5:
                cout << "Saliendo del programa...\n";
                break;

            default:
                cout << "Opcion incorrecta.\n";
        }

    } while (opcion != 5);

    return 0;
}