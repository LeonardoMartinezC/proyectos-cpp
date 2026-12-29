#include "Inventario.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

Inventario::Inventario(const std::string& ruta) : ruta(ruta) {}

bool Inventario::cargar() {
    std::ifstream archivo(ruta);
    if (!archivo) {
        std::error_code error;
        bool existe = std::filesystem::exists(ruta, error);
        if (existe || error) {
            return false;
        }
    }

    std::map<int, Producto> cargados;
    std::string linea;
    while (std::getline(archivo, linea)) {
        if (linea.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }

        std::istringstream entrada(linea);
        int codigo, cantidad, minimo;
        std::string nombre;
        char extra;
        if (!(entrada >> codigo >> std::quoted(nombre) >> cantidad >> minimo) ||
            (entrada >> extra)) {
            return false;
        }

        Producto producto(nombre, cantidad, minimo);
        if (codigo <= 0 || !producto.esValido() || !cargados.emplace(codigo, producto).second) {
            return false;
        }
    }

    if (archivo.is_open() && (!archivo.eof() || archivo.bad())) {
        return false;
    }
    registros.swap(cargados);
    return true;
}

Resultado Inventario::agregar(int codigo, const Producto& producto) {
    if (codigo <= 0 || !producto.esValido()) {
        return Resultado::datosInvalidos;
    }
    if (!registros.emplace(codigo, producto).second) {
        return Resultado::codigoRepetido;
    }
    if (!guardar()) {
        registros.erase(codigo);
        return Resultado::errorArchivo;
    }
    return Resultado::correcto;
}

Resultado Inventario::mover(int codigo, int cambio) {
    auto posicion = registros.find(codigo);
    if (posicion == registros.end()) {
        return Resultado::noEncontrado;
    }

    Producto& producto = posicion->second;
    Producto anterior = producto;
    if (cambio == 0 || !producto.ajustarCantidad(cambio)) {
        return Resultado::cantidadInvalida;
    }
    if (!guardar()) {
        producto = anterior;
        return Resultado::errorArchivo;
    }
    return Resultado::correcto;
}

const std::map<int, Producto>& Inventario::productos() const {
    return registros;
}

bool Inventario::guardar() const {
    // Primero escribe una copia temporal para conservar el archivo si falla la escritura.
    std::string temporal = ruta + ".tmp";
    std::ofstream archivo(temporal);
    if (!archivo) {
        return false;
    }

    for (const auto& [codigo, producto] : registros) {
        archivo << codigo << ' ' << std::quoted(producto.getNombre()) << ' '
                << producto.getCantidad() << ' ' << producto.getMinimo() << '\n';
    }
    archivo.close();

    std::error_code error;
    if (archivo) {
        std::filesystem::rename(temporal, ruta, error);
        if (!error) {
            return true;
        }
    }
    std::filesystem::remove(temporal, error);
    return false;
}
