#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Libro {
    string titulo;
    bool prestado;
};

vector<Libro> cargarLibros() {
    vector<Libro> libros;
    ifstream archivo("libros.txt");

    if (!archivo) {
        cout << "No pude abrir libros.txt.\n";
        return libros;
    }

    string titulo;
    while (getline(archivo, titulo)) {
        if (!titulo.empty() && titulo.back() == '\r') {
            titulo.pop_back();
        }
        if (titulo.find_first_not_of(" \t") != string::npos) {
            libros.push_back({titulo, false});
        }
    }

    cout << "Libros cargados: " << libros.size() << '\n';
    return libros;
}

void mostrarLibros(const vector<Libro>& libros) {
    for (size_t i = 0; i < libros.size(); i++) {
        cout << i + 1 << ". " << libros[i].titulo;
        if (libros[i].prestado) {
            cout << " (prestado)\n";
        } else {
            cout << " (disponible)\n";
        }
    }
}

int main() {
    vector<Libro> libros = cargarLibros();
    string opcion;

    while (true) {
        cout << "\nBiblioteca\n";
        cout << "1. Agregar libro\n";
        cout << "2. Ver libros\n";
        cout << "3. Prestar libro\n";
        cout << "4. Devolver libro\n";
        cout << "5. Salir\n";
        cout << "Elige una opcion: ";

        if (!getline(cin, opcion) || opcion == "5") {
            break;
        }

        if (opcion == "1") {
            cout << "Escribe el titulo: ";
            string titulo;
            if (!getline(cin, titulo)) {
                break;
            }

            if (titulo.find_first_not_of(" \t") == string::npos) {
                cout << "El titulo esta vacio.\n";
            } else {
                libros.push_back({titulo, false});
                cout << "Libro agregado.\n";
            }
        } else if (opcion == "2" || opcion == "3" || opcion == "4") {
            if (libros.empty()) {
                cout << "Todavia no hay libros.\n";
                continue;
            }

            mostrarLibros(libros);
            if (opcion == "2") {
                continue;
            }

            cout << "Numero del libro: ";
            string linea;
            if (!getline(cin, linea)) {
                break;
            }

            istringstream entrada(linea);
            int numero;
            char extra;
            if (!(entrada >> numero) || numero < 1 ||
                static_cast<size_t>(numero) > libros.size() || (entrada >> extra)) {
                cout << "Numero de libro invalido.\n";
                continue;
            }

            Libro& libro = libros[numero - 1];
            bool prestar = opcion == "3";
            if (libro.prestado == prestar) {
                if (prestar) {
                    cout << "Ese libro ya esta prestado.\n";
                } else {
                    cout << "Ese libro ya esta disponible.\n";
                }
            } else {
                libro.prestado = prestar;
                if (prestar) {
                    cout << "Libro prestado.\n";
                } else {
                    cout << "Libro devuelto.\n";
                }
            }
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}
