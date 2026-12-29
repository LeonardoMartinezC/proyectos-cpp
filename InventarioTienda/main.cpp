#include "Inventario.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool leerEntero(const string& mensaje, int minimo, int& numero) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            return false;
        }

        istringstream entrada(linea);
        char extra;
        if ((entrada >> numero) && numero >= minimo && !(entrada >> extra)) {
            return true;
        }
        cout << "Escribe un entero mayor o igual a " << minimo << ".\n";
    }
}

void mostrarProductos(const Inventario& inventario, bool soloStockBajo) {
    int mostrados = 0;
    for (const auto& [codigo, producto] : inventario.productos()) {
        if (soloStockBajo && !producto.stockBajo()) {
            continue;
        }

        cout << codigo << " - " << producto.getNombre() << " | Existencias: "
             << producto.getCantidad() << " | Minimo: " << producto.getMinimo() << '\n';
        mostrados++;
    }
    if (mostrados == 0) {
        cout << (soloStockBajo ? "No hay productos con stock bajo.\n"
                              : "Todavia no hay productos.\n");
    }
}

void mostrarResultado(Resultado resultado, const string& mensaje) {
    switch (resultado) {
        case Resultado::correcto:
            cout << mensaje << '\n';
            break;
        case Resultado::datosInvalidos:
            cout << "Revisa el nombre y los datos del producto.\n";
            break;
        case Resultado::codigoRepetido:
            cout << "Ya existe un producto con ese codigo.\n";
            break;
        case Resultado::noEncontrado:
            cout << "No encontre un producto con ese codigo.\n";
            break;
        case Resultado::cantidadInvalida:
            cout << "El movimiento deja una cantidad fuera de rango.\n";
            break;
        case Resultado::errorArchivo:
            cout << "No se pudo guardar el cambio en inventario.txt.\n";
            break;
    }
}

int main() {
    Inventario inventario("inventario.txt");
    if (!inventario.cargar()) {
        cout << "No se pudo cargar inventario.txt. Revisa el archivo.\n";
        return 1;
    }
    cout << "Productos cargados: " << inventario.productos().size() << '\n';

    while (true) {
        cout << "\nInventario de tienda\n";
        cout << "1. Agregar producto\n";
        cout << "2. Ver inventario\n";
        cout << "3. Registrar entrada\n";
        cout << "4. Registrar salida\n";
        cout << "5. Ver productos con stock bajo\n";
        cout << "6. Salir\n";

        int opcion;
        if (!leerEntero("Elige una opcion: ", 1, opcion) || opcion == 6) {
            break;
        }

        if (opcion == 1) {
            int codigo, cantidad, minimo;
            if (!leerEntero("Codigo del producto: ", 1, codigo)) {
                break;
            }

            string nombre;
            cout << "Nombre del producto: ";
            if (!getline(cin, nombre) ||
                !leerEntero("Cantidad inicial: ", 0, cantidad) ||
                !leerEntero("Minimo deseado: ", 0, minimo)) {
                break;
            }

            Producto producto(nombre, cantidad, minimo);
            mostrarResultado(inventario.agregar(codigo, producto), "Producto agregado.");
        } else if (opcion == 2 || opcion == 5) {
            mostrarProductos(inventario, opcion == 5);
        } else if (opcion == 3 || opcion == 4) {
            int codigo, cantidad;
            if (!leerEntero("Codigo del producto: ", 1, codigo) ||
                !leerEntero("Cantidad: ", 1, cantidad)) {
                break;
            }

            int cambio = opcion == 3 ? cantidad : -cantidad;
            mostrarResultado(inventario.mover(codigo, cambio), "Movimiento registrado.");
        } else {
            cout << "Opcion invalida.\n";
        }
    }
}
