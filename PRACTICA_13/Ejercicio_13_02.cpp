// Materia: Programación I, Paralelo 4
// Autor: Canedo Peña Dylan Fabricio
// Carrera del estudiante: Ingeniería Mecatrónica
// Fecha creación: 02/12/2026
// Número de ejercicio: 2

#include <iostream>
#include <fstream>
#include <cstring>
#include <sstream>
using namespace std;

struct Producto {
    int codigo;
    char nombre[30];
    int cantidadInicial;
    float precio;
};

struct Venta {
    char ci[15];
    char nombre[50];
    int codigo;
    int cantidad;
};

int cantidadVendida(int codigo) {
    ifstream archivo("VENTAS.txt");
    string linea;
    int total = 0;

    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string ci, nombre, cod, cant;

        getline(ss, ci, ';');
        getline(ss, nombre, ';');
        getline(ss, cod, ';');
        getline(ss, cant, ';');

        if (stoi(cod) == codigo) {
            total += stoi(cant);
        }
    }

    archivo.close();
    return total;
}

void adicionarProducto() {
    Producto p, aux;
    bool existe = false;

    cout << "Codigo: ";
    cin >> p.codigo;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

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

    cout << "Nombre del producto: ";
    cin.getline(p.nombre, 30);

    cout << "Cantidad inicial: ";
    cin >> p.cantidadInicial;

    cout << "Precio unitario: ";
    cin >> p.precio;

    if (p.cantidadInicial < 0 || p.precio < 0) {
        cout << "Datos invalidos.\n";
        return;
    }

    ofstream salida("PRODUCTOS.BIN", ios::binary | ios::app);
    salida.write((char*)&p, sizeof(p));
    salida.close();

    cout << "Producto registrado.\n";
}

void listadoProductos() {
    Producto p;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    cout << "\nCODIGO\tNOMBRE\t\tINICIAL\tPRECIO\tVENDIDA\tTOTAL\n";

    while (archivo.read((char*)&p, sizeof(p))) {
        int vendida = cantidadVendida(p.codigo);

        cout << p.codigo << "\t";
        cout << p.nombre << "\t\t";
        cout << p.cantidadInicial << "\t";
        cout << p.precio << "\t";
        cout << vendida << "\t";
        cout << vendida * p.precio << endl;
    }

    archivo.close();
}

void buscarProducto() {
    Producto p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo del producto: ";
    cin >> codigo;

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(p))) {
        if (p.codigo == codigo) {
            cout << "\nCodigo: " << p.codigo;
            cout << "\nNombre: " << p.nombre;
            cout << "\nCantidad inicial: " << p.cantidadInicial;
            cout << "\nPrecio: " << p.precio << endl;
            encontrado = true;
            break;
        }
    }

    archivo.close();

    if (!encontrado) {
        cout << "Producto no encontrado.\n";
    }
}

void modificarProducto() {
    Producto p;
    int codigo;
    bool encontrado = false;

    cout << "Codigo del producto a modificar: ";
    cin >> codigo;

    fstream archivo("PRODUCTOS.BIN", ios::binary | ios::in | ios::out);

    while (archivo.read((char*)&p, sizeof(p))) {
        if (p.codigo == codigo) {
            cout << "Nuevo nombre: ";
            cin.ignore();
            cin.getline(p.nombre, 30);

            cout << "Nueva cantidad inicial: ";
            cin >> p.cantidadInicial;

            cout << "Nuevo precio: ";
            cin >> p.precio;

            if (p.cantidadInicial < 0 || p.precio < 0) {
                cout << "Datos invalidos.\n";
                archivo.close();
                return;
            }

            archivo.seekp(-static_cast<streamoff>(sizeof(p)), ios::cur);
            archivo.write((char*)&p, sizeof(p));

            encontrado = true;
            break;
        }
    }

    archivo.close();

    if (encontrado) {
        cout << "Producto modificado.\n";
    } else {
        cout << "Producto no encontrado.\n";
    }
}

void adicionarVenta() {
    Producto p;
    Venta v;
    bool encontrado = false;

    cout << "CI del cliente: ";
    cin >> v.ci;
    cin.ignore();

    cout << "Nombre del cliente: ";
    cin.getline(v.nombre, 50);

    cout << "Codigo del producto: ";
    cin >> v.codigo;

    cout << "Cantidad comprada: ";
    cin >> v.cantidad;

    if (v.cantidad <= 0) {
        cout << "Cantidad invalida.\n";
        return;
    }

    ifstream archivo("PRODUCTOS.BIN", ios::binary);

    while (archivo.read((char*)&p, sizeof(p))) {
        if (p.codigo == v.codigo) {
            encontrado = true;

            if (cantidadVendida(v.codigo) + v.cantidad > p.cantidadInicial) {
                cout << "No existe suficiente stock.\n";
                archivo.close();
                return;
            }

            break;
        }
    }

    archivo.close();

    if (!encontrado) {
        cout << "Producto no encontrado.\n";
        return;
    }

    ofstream ventas("VENTAS.txt", ios::app);

    ventas << v.ci << "; "
           << v.nombre << "; "
           << v.codigo << "; "
           << v.cantidad << endl;

    ventas.close();

    cout << "Venta registrada correctamente.\n";
}

int main() {
    int opcion;

    do {
        cout << "\n===== MENU FARMACIAS CHAVEZ =====\n";
        cout << "1. Adicionar producto\n";
        cout << "2. Listado de productos\n";
        cout << "3. Buscar producto por codigo\n";
        cout << "4. Modificar producto\n";
        cout << "5. Adicionar ventas del producto\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                adicionarProducto();
                break;
            case 2:
                listadoProductos();
                break;
            case 3:
                buscarProducto();
                break;
            case 4:
                modificarProducto();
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