#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <map>
#include <string>
#include "Producto.h"

enum class Resultado {
    correcto,
    datosInvalidos,
    codigoRepetido,
    noEncontrado,
    cantidadInvalida,
    errorArchivo
};

class Inventario {
public:
    explicit Inventario(const std::string& ruta);

    bool cargar();
    Resultado agregar(int codigo, const Producto& producto);
    Resultado mover(int codigo, int cambio);
    const std::map<int, Producto>& productos() const;

private:
    bool guardar() const;

    std::string ruta;
    std::map<int, Producto> registros;
};

#endif
