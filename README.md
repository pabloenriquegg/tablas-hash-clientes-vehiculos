# Hash Table en C: Gestión de Clientes y Vehículos

Proyecto de la asignatura **Estructura de Datos y Algoritmos** (curso 2023-2024).  
Implementación en **C** de tablas hash para gestionar información de clientes y vehículos.

## Archivos del proyecto
- `gestorClientesP.c`: implementación de tabla hash para **clientes**, con inserción, búsqueda, guardado en archivo y precarga de datos.
- `gestorVehiculos03.c`: implementación de tabla hash para **vehículos**, con manejo de colisiones mediante encadenamiento.
- `gestorVehiculosP.docx`: memoria explicativa con introducción, desarrollo, implementación de funciones y conclusiones.

## Funcionalidades principales
- **Inserción** de clientes o vehículos en la tabla hash.
- **Búsqueda** por identificador.
- **Visualización** de los elementos almacenados.
- **Guardado** en fichero (`clientes.txt`).
- **Precarga de datos** de ejemplo.
- **Menú interactivo** para probar las operaciones.

## Ejecución
Compilar con `gcc`:

```bash
# Compilar gestor de clientes
gcc gestorClientesP.c -o gestorClientes

# Compilar gestor de vehículos
gcc gestorVehiculos03.c -o gestorVehiculos

# Ejecutar
./gestorClientes
./gestorVehiculos

## Conclusiones

El proyecto demuestra cómo utilizar tablas hash en C para almacenar y recuperar información de manera eficiente.
Se implementan dos enfoques distintos:

Dispersión con sondeo lineal (gestor de clientes).

Dispersión con encadenamiento (gestor de vehículos).

Este trabajo permitió afianzar el uso de estructuras de datos avanzadas y técnicas de manejo de colisiones en tablas hash.

# Estructura
tablas-hash-clientes-vehiculos/
│── README.md
│── .gitignore
│── gestorClientesP.c
│── gestorVehiculos03.c
│── docs/
    └── gestorVehiculosP.docx