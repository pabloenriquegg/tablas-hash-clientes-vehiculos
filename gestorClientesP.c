/*
Autores:
Pablo 
Fecha de elaboracion: 10/06/2024
Nombre de la asignatura: Estructura de Datos y Algoritmos
Actividad: UD6. Tablas Hash  -  Trabajo Colaborativo (Realizado yo solo)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 100

typedef struct {
    char nombre[50];
    int id;
    char vehiculoNombre[50];
    char matricula[20];
} Cliente;

typedef struct {
    Cliente cliente;
    int ocupado;
} HashTabla;

HashTabla tablaHash[TAM];

int hash(int id) {
    return id % TAM;
}

void inicializarTabla() {
    for (int i = 0; i < TAM; i++) {
        tablaHash[i].ocupado = 0;
    }
}

int insertarCliente(Cliente cliente) {
    int pos = hash(cliente.id);
    int i = 0;

    while (tablaHash[pos].ocupado && i < TAM) {
        if (tablaHash[pos].cliente.id == cliente.id) {
            printf("Error: El ID de usuario ya existe.\n");
            return 0;
        }
        pos = (pos + 1) % TAM;
        i++;
    }

    if (i < TAM) {
        tablaHash[pos] = (HashTabla) {cliente, 1};
        return 1;
    } else {
        printf("No se ha podido insertar el cliente ya que la tabla esta llena.\n");
        return 0;
    }
}

void mostrarClientes() {
    for (int i = 0; i < TAM; i++) {
        if (tablaHash[i].ocupado) {
            printf("ID: %d\n", tablaHash[i].cliente.id);
            printf("Nombre: %s\n", tablaHash[i].cliente.nombre);
            printf("Vehiculo: %s\n", tablaHash[i].cliente.vehiculoNombre);
            printf("Matricula: %s\n\n", tablaHash[i].cliente.matricula);
        }
    }
}

Cliente buscarCliente(int id) {
    int pos = hash(id);
    int i = 0;

    while (tablaHash[pos].ocupado && tablaHash[pos].cliente.id != id && i < TAM) {
        pos = (pos + 1) % TAM;
        i++;
    }

    if (tablaHash[pos].ocupado && tablaHash[pos].cliente.id == id) {
        return tablaHash[pos].cliente;
    } else {
        Cliente clienteVacia;
        memset(&clienteVacia, 0, sizeof(Cliente));
        return clienteVacia;
    }
}

void guardarClientes() {
    FILE *f = fopen("clientes.txt", "w");
    if (f == NULL) {
        printf("No se han podido guardar los clientes.\n");
        return;
    }
    for (int i = 0; i < TAM; i++) {
        if (tablaHash[i].ocupado) {
            fprintf(f, "%s\n%d\n%s\n%s\n", tablaHash[i].cliente.nombre, tablaHash[i].cliente.id, tablaHash[i].cliente.vehiculoNombre, tablaHash[i].cliente.matricula);
        }
    }
    fclose(f);
    printf("Los clientes se han guardado correctamente.\n");
}

void precargarClientes() {
    Cliente clientes[] = {
        {"Pablo Guntin", 11223344, "Toyota Corolla GR", "1234BCD"},
        {"Ievgen Mykhailo", 87654321, "Renault Clio", "5678ABC"},
        {"Ivan Diaz", 45678901, "Ford Fiesta", "9012DEF"},
        {"Pedro Fernandez", 23456789, "Opel Corsa", "3456GHI"},
        {"Laura Gutierrez", 67890123, "Peugeot 208 GT", "7890JKL"}
    };
    for (int i = 0; i < 5; i++) {
        insertarCliente(clientes[i]);
    }
    printf("Se han precargado 5 clientes.\n");
}

void mostrarMenu() {
    printf("Menu:\n");
    printf("1. Anadir cliente\n");
    printf("2. Mostrar clientes\n");
    printf("3. Buscar cliente por ID\n");
    printf("4. Guardar clientes en archivo\n");
    printf("5. Precargar clientes (solo una vez)\n");
    printf("6. Salir\n");
    printf("Opcion: ");
}

int main() {
    int opcion;
    int precargado = 0;
    inicializarTabla();

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        getchar(); 

        switch (opcion) {
            case 1: {
                Cliente cliente;
                printf("Introduzca el nombre del cliente: ");
                fgets(cliente.nombre, sizeof(cliente.nombre), stdin);
                cliente.nombre[strcspn(cliente.nombre, "\n")] = 0; 
                printf("Introduzca el ID del cliente: ");
                scanf("%d", &cliente.id);
                getchar(); 
                printf("Introduzca el nombre del vehiculo: ");
                fgets(cliente.vehiculoNombre, sizeof(cliente.vehiculoNombre), stdin);
                cliente.vehiculoNombre[strcspn(cliente.vehiculoNombre, "\n")] = 0; 
                printf("Inserte la matricula del vehiculo: ");
                fgets(cliente.matricula, sizeof(cliente.matricula), stdin);
                cliente.matricula[strcspn(cliente.matricula, "\n")] = 0;
                insertarCliente(cliente);
                break;
            }
            case 2:
                mostrarClientes();
                break;
            case 3: {
                int id;
                printf("Introduzca el ID del cliente a buscar, solo numerico: ");
                scanf("%d", &id);
                Cliente cliente = buscarCliente(id);
                if (cliente.id != 0) {
                    printf("Nombre: %s\n", cliente.nombre);
                    printf("Vehiculo: %s\n", cliente.vehiculoNombre);
                    printf("Matricula: %s\n", cliente.matricula);
                } else {
                    printf("No se ha encontrado el cliente con ese ID\n");
                }
                break;
            }
            case 4:
                guardarClientes();
                break;
            case 5:
                if (!precargado) {
                    precargarClientes();
                    precargado = 1;
                } else {
                    printf("Se han precargado los clientes correctamente.\n");
                }
                break;
            case 6:
                printf("Estas saliendo del programa...\n");
                break;
            default:
                printf("Opcion no valida.\n");
        }
    } while (opcion != 6);

    return 0;
}
