#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <limits>
#include <string>

class Producto {
public:
    Producto(const std::string& nombre, int cantidad, int minimo)
        : nombre(nombre), cantidad(cantidad), minimo(minimo) {}

    const std::string& getNombre() const { return nombre; }
    int getCantidad() const { return cantidad; }
    int getMinimo() const { return minimo; }

    bool esValido() const {
        return nombre.find_first_not_of(" \t") != std::string::npos &&
               nombre.find_first_of("\r\n") == std::string::npos &&
               cantidad >= 0 && minimo >= 0;
    }

    bool stockBajo() const {
        return cantidad <= minimo;
    }

    bool ajustarCantidad(int cambio) {
        long long nuevaCantidad = static_cast<long long>(cantidad) + cambio;
        if (nuevaCantidad < 0 || nuevaCantidad > std::numeric_limits<int>::max()) {
            return false;
        }
        cantidad = static_cast<int>(nuevaCantidad);
        return true;
    }

private:
    std::string nombre;
    int cantidad;
    int minimo;
};

#endif
