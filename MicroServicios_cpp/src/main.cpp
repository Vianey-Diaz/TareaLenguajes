/*
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Prototipos
void agregarProducto();
void mostrarProductos();

int main() {
    int opcion;

    do {
        cout << "\n===== MENU REGISTRO DE PRODUCTOS =====\n";
        cout << "1. Agregar producto\n";
        cout << "2. Mostrar productos\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            agregarProducto();
        }
        else if (opcion == 2) {
            mostrarProductos();
        }
        else if (opcion == 3) {
            cout << "Saliendo del programa...\n";
        }
        else {
            cout << "Opcion invalida\n";
        }

    } while (opcion != 3);

    return 0;
}

// Funcion para guardar productos en archivo
void agregarProducto() {
    ofstream archivo("data.txt", ios::app);

    string nombre;
    double precio;

    cout << "Nombre del producto: ";
    cin.ignore();
    getline(cin, nombre);

    cout << "Precio: ";
    cin >> precio;

    archivo << nombre << "," << precio << endl;

    archivo.close();

    cout << "Producto guardado correctamente\n";
}

// Funcion para leer productos
void mostrarProductos() {
    ifstream archivo("data.txt");
    string linea;

    cout << "\n--- LISTA DE PRODUCTOS ---\n";

    while (getline(archivo, linea)) {
        cout << linea << endl;
    }

    archivo.close();
}
*/


//Creacion para un entorno tipo API 

#include <iostream>
#include "httplib.h"
#include <fstream>

using namespace std;
using namespace httplib;

int main() {
    Server svr;

    svr.Get("/", [](const Request&, Response& res) {
        res.set_content("Microservicio C++ funcionando correctamente", "text/plain");
    });

    svr.Get("/Lista de productos", [](const Request&, Response& res) {
        ifstream archivo("data.txt");
        string contenido, linea;

        while (getline(archivo, linea)) {
            contenido += linea + "\n";
        }

        archivo.close();

        res.set_content(contenido, "text/plain");
    });

    int port = 8080;
    if (const char* p = getenv("PORT")) {
        port = atoi(p);
    }

    cout << "Servidor activo en puerto " << port << endl;
    svr.listen("0.0.0.0", port);

    return 0;
}