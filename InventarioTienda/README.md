# Inventario de tienda

Programa de consola para registrar productos y controlar las existencias. La clase `Producto` guarda el nombre, la cantidad y el mínimo. La clase `Inventario` organiza los productos por código y se encarga de leer y guardar el archivo.

Desde la carpeta `InventarioTienda`, compila y ejecuta en PowerShell:

```powershell
g++ -std=c++17 main.cpp Inventario.cpp -o inventario.exe
.\inventario.exe
```

`inventario.txt` tiene un producto por línea. Cada línea lleva el código, el nombre entre comillas, las existencias y el mínimo. Los cambios del menú se guardan en ese mismo archivo. Un producto aparece en la lista de stock bajo cuando sus existencias llegan al mínimo o bajan de él.
