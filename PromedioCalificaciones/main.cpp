#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

bool leerCalificacion(const string& linea, double& calificacion) {
    istringstream entrada(linea);
    char extra;
    return (entrada >> calificacion) && calificacion >= 0 &&
           calificacion <= 10 && !(entrada >> extra);
}

vector<double> cargarCalificaciones() {
    vector<double> calificaciones;
    ifstream archivo("calificaciones.txt");

    if (!archivo) {
        cout << "No pude abrir calificaciones.txt.\n";
        return calificaciones;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }

        double calificacion;
        if (leerCalificacion(linea, calificacion)) {
            calificaciones.push_back(calificacion);
        } else {
            cout << "Calificacion invalida en el archivo: " << linea << '\n';
        }
    }

    cout << "Calificaciones cargadas: " << calificaciones.size() << '\n';
    return calificaciones;
}

int main() {
    vector<double> calificaciones = cargarCalificaciones();
    string opcion;

    while (true) {
        cout << "\nCalificaciones\n";
        cout << "1. Agregar calificacion\n";
        cout << "2. Ver calificaciones\n";
        cout << "3. Ver resumen\n";
        cout << "4. Salir\n";
        cout << "Elige una opcion: ";

        if (!getline(cin, opcion) || opcion == "4") {
            break;
        }

        if (opcion == "1") {
            cout << "Escribe la calificacion (de 0 a 10): ";
            string linea;
            if (!getline(cin, linea)) {
                break;
            }

            double calificacion;
            if (!leerCalificacion(linea, calificacion)) {
                cout << "Calificacion invalida.\n";
            } else {
                calificaciones.push_back(calificacion);
                cout << "Calificacion agregada.\n";
            }
        } else if (opcion == "2" || opcion == "3") {
            if (calificaciones.empty()) {
                cout << "Todavia no hay calificaciones.\n";
                continue;
            }

            if (opcion == "2") {
                for (size_t i = 0; i < calificaciones.size(); i++) {
                    cout << i + 1 << ". " << calificaciones[i] << '\n';
                }
            } else {
                double suma = 0;
                double mayor = calificaciones[0];
                int aprobadas = 0;

                for (double calificacion : calificaciones) {
                    suma += calificacion;
                    if (calificacion > mayor) {
                        mayor = calificacion;
                    }
                    if (calificacion >= 6) {
                        aprobadas++;
                    }
                }

                double promedio = suma / calificaciones.size();
                cout << "Promedio: " << promedio << '\n';
                cout << "Calificacion mas alta: " << mayor << '\n';
                cout << "Aprobadas: " << aprobadas << " de " << calificaciones.size() << '\n';
                if (promedio >= 6) {
                    cout << "Aprobaste.\n";
                } else {
                    cout << "Reprobaste.\n";
                }
            }
        } else {
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}
