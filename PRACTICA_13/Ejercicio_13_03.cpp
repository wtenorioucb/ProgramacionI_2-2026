// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 3

#include <iostream>
#include <fstream>
#include <cstring>
#include <sstream>
using namespace std;

struct Pizza {
    int codigo;
    char nombre[30];
    char tipo[20];
    char tamano[20];
    float precio;
};

int cantidadVendida(int codigo, char tamano[]) {
    ifstream archivo("VENTAS.TXT");
    string linea;
    int total = 0;

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string ci, cod, tam, cant;

        getline(ss, ci, ';');
        getline(ss, cod, ';');
        getline(ss, tam, ';');
        getline(ss, cant, ';');

        if (stoi(cod) == codigo && tam == tamano) {
            total += stoi(cant);
        }
    }

    archivo.close();
    return total;
}

void adicionarPizza() {
    Pizza p, aux;
    bool existe = false;

    cout << "Codigo: ";
    cin >> p.codigo;

    ifstream archivo("PRODUCTO.BIN", ios::binary);

    while (archivo.read((char*)&aux, sizeof(aux))) {
        if (aux.codigo == p.codigo) {
            existe = true;
            break;
        }
    }

    archivo.close();

    if (existe) {
        cout << "El codigo ya existe.\n";
        return;
    }

    cin.ignore();

    cout << "Nombre: ";
    cin.getline(p.nombre, 30);

    cout << "Tipo (TRADICIONAL/ESPECIAL): ";
    cin.getline(p.tipo, 20);

    if (strcmp(p.tipo, "TRADICIONAL") != 0 &&
        strcmp(p.tipo, "ESPECIAL") != 0) {
        cout << "Tipo incorrecto.\n";
        return;
    }

    cout << "Tamano (XS/MEDIANA/GRANDE/FAMILIAR/INTERMINABLE): ";
    cin.getline(p.tamano, 20);

    cout << "Precio tradicional: ";
    cin >> p.precio;

    if (p.precio < 0) {
        cout << "Precio invalido.\n";
        return;
    }

    if (strcmp(p.tipo, "ESPECIAL") == 0) {
        p.precio = p.precio * 1.10;
    }

    ofstream salida("PRODUCTO.BIN", ios::binary | ios::app);
    salida.write((char*)&p, sizeof(p));
    salida.close();

    cout << "Pizza registrada correctamente.\n";
}

void listadoPizzas() {
    Pizza p;

    ifstream archivo("PRODUCTO.BIN", ios::binary);

    cout << "\n===== LISTADO DE PIZZAS =====\n";
    cout << "CODIGO\tNOMBRE\tTIPO\tTAMANO\tPRECIO\tCANTIDAD\n";

    while (archivo.read((char*)&p, sizeof(p))) {
        int cantidad = cantidadVendida(p.codigo, p.tamano);

        cout << p.codigo << "\t";
        cout << p.nombre << "\t";
        cout << p.tipo << "\t";
        cout << p.tamano << "\t";
        cout << p.precio << "\t";
        cout << cantidad << endl;
    }

    archivo.close();
}

void modificarPrecio() {
    Pizza p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo de la pizza: ";
    cin >> codigo;

    fstream archivo("PRODUCTO.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(p))) {
        if (p.codigo == codigo) {
            float precio;

            cout << "Nuevo precio tradicional: ";
            cin >> precio;

            if (precio < 0) {
                cout << "Precio invalido.\n";
                archivo.close();
                return;
            }

            if (strcmp(p.tipo, "ESPECIAL") == 0) {
                p.precio = precio * 1.10;
            } else {
                p.precio = precio;
            }

            archivo.seekp(-static_cast<streamoff>(sizeof(p)), ios::cur);
            archivo.write((char*)&p, sizeof(p));

            encontrado = true;
            break;
        }
    }

    archivo.close();

    if (encontrado) {
        cout << "Precio modificado correctamente.\n";
    } else {
        cout << "Pizza no encontrada.\n";
    }
}

void eliminarPizza() {
    Pizza p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo de la pizza a eliminar: ";
    cin >> codigo;

    ifstream entrada("PRODUCTO.BIN", ios::binary);
    ofstream temporal("TEMP.BIN", ios::binary);

    while (entrada.read((char*)&p, sizeof(p))) {
        if (p.codigo == codigo) {
            encontrado = true;
        } else {
            temporal.write((char*)&p, sizeof(p));
        }
    }

    entrada.close();
    temporal.close();

    if (encontrado) {
        remove("PRODUCTO.BIN");
        rename("TEMP.BIN", "PRODUCTO.BIN");
        cout << "Pizza eliminada correctamente.\n";
    } else {
        remove("TEMP.BIN");
        cout << "Pizza no encontrada.\n";
    }
}

void adicionarVenta() {
    Pizza p;
    char ci[15];
    char tamano[20];
    int codigo, cantidad;
    bool encontrado = false;

    cout << "Carnet del cliente: ";
    cin >> ci;

    cout << "Codigo de la pizza: ";
    cin >> codigo;
    cin.ignore();

    cout << "Tamano: ";
    cin.getline(tamano, 20);

    cout << "Cantidad de pizzas: ";
    cin >> cantidad;

    if (cantidad <= 0) {
        cout << "Cantidad invalida.\n";
        return;
    }

    ifstream archivo("PRODUCTO.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(p))) {
        if (p.codigo == codigo && strcmp(p.tamano, tamano) == 0) {
            encontrado = true;
            break;
        }
    }

    archivo.close();

    if (!encontrado) {
        cout << "Pizza o tamano no encontrado.\n";
        return;
    }

    ofstream ventas("VENTAS.TXT", ios::app);

    ventas << ci << ";"
           << codigo << ";"
           << tamano << ";"
           << cantidad << endl;

    ventas.close();

    cout << "Venta registrada correctamente.\n";
}

int main() {
    int opcion;

    do {
        cout << "\n===== MENU PIZZERIA ELIS =====\n";
        cout << "1. Adicionar pizza\n";
        cout << "2. Listado de pizzas\n";
        cout << "3. Modificar precio de pizza\n";
        cout << "4. Eliminar pizza\n";
        cout << "5. Adicionar venta de pizzas\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                adicionarPizza();
                break;
            case 2:
                listadoPizzas();
                break;
            case 3:
                modificarPrecio();
                break;
            case 4:
                eliminarPizza();
                break;
            case 5:
                adicionarVenta();
                break;
            case 6:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion incorrecta.\n";
        }

    } while (opcion != 6);

    return 0;
}
