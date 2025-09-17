#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

typedef struct Vehiculo {
    char nombre[50];
    char id[20];
    char vehiculoNombre[50];
    char matricula[20];
    struct Vehiculo* siguiente;
} Vehiculo;

Vehiculo* tablaHash[TABLE_SIZE];

unsigned int hash(char* id) {
    unsigned int hashValue = 0;
    for (int i = 0; id[i] != '\0'; i++) {
        hashValue = 31 * hashValue + id[i];
    }
    return hashValue % TABLE_SIZE;
}

void inicializarTabla() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        tablaHash[i] = NULL;
    }
}

Vehiculo* crearVehiculo(char* nombre, char* id, char* vehiculoNombre, char* matricula) {
    Vehiculo* nuevoVehiculo = (Vehiculo*)malloc(sizeof(Vehiculo));
    strcpy(nuevoVehiculo->nombre, nombre);
    strcpy(nuevoVehiculo->id, id);
    strcpy(nuevoVehiculo->vehiculoNombre, vehiculoNombre);
    strcpy(nuevoVehiculo->matricula, matricula);
    nuevoVehiculo->siguiente = NULL;
    return nuevoVehiculo;
}

void insertarVehiculo(char* nombre, char* id, char* vehiculoNombre, char* matricula) {
    unsigned int indice = hash(id);
    Vehiculo* nuevoVehiculo = crearVehiculo(nombre, id, vehiculoNombre, matricula);

    if (tablaHash[indice] == NULL) {
        tablaHash[indice] = nuevoVehiculo;
    } else {
        Vehiculo* temp = tablaHash[indice];
        while (temp->siguiente != NULL) {
            if (strcmp(temp->id, id) == 0) {
                printf("Error: El ID de usuario ya existe.\n");
                free(nuevoVehiculo);
                return;
            }
            temp = temp->siguiente;
        }
        temp->siguiente = nuevoVehiculo;
    }
}

void mostrarClientes() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Vehiculo* temp = tablaHash[i];
        while (temp != NULL) {
            printf("Nombre: %s, ID: %s, Vehiculo: %s, Matricula: %s\n", temp->nombre, temp->id, temp->vehiculoNombre, temp->matricula);
            temp = temp->siguiente;
        }
    }
}

void buscarClientePorID(char* id) {
    unsigned int indice = hash(id);
    Vehiculo* temp = tablaHash[indice];
    while (temp != NULL) {
        if (strcmp(temp->id, id) == 0) {
            printf("Nombre: %s, ID: %s, Vehiculo: %s, Matricula: %s\n", temp->nombre, temp->id, temp->vehiculoNombre, temp->matricula);
            return;
        }
        temp = temp->siguiente;
    }
    printf("No existe cliente con el ID: %s\n", id);
}

void guardarEnFichero() {
    FILE* fichero = fopen("clientes.txt", "w");
    if (fichero == NULL) {
        printf("Error al abrir el fichero.\n");
        return;
    }
    for (int i = 0; i < TABLE_SIZE; i++) {
        Vehiculo* temp = tablaHash[i];
        while (temp != NULL) {
            fprintf(fichero, "Nombre: %s, ID: %s, Vehiculo: %s, Matricula: %s\n", temp->nombre, temp->id, temp->vehiculoNombre, temp->matricula);
            temp = temp->siguiente;
        }
    }
    fclose(fichero);
    printf("Datos guardados en clientes.txt\n");
}

void precargarDatos() {
    insertarVehiculo("Pablo Guntin", "12345678J", "Toyota Corolla GR", "6789HNF");
    insertarVehiculo("Ievgen Mykhailov", "83443456L", "Kia Rio", "9021YDF");
    insertarVehiculo("Ivan Diaz", "33442233P", "Chevrolet Camaro", "1243PYT");
    insertarVehiculo("Maria Gomez", "99887766Q", "Opel Corsa Swing", "0102DPM");
}

void mostrarMenu() {
    printf("Menu:\n");
    printf("1. Anadir cliente\n");
    printf("2. Mostrar clientes\n");
    printf("3. Buscar cliente por ID\n");
    printf("4. Guardar en fichero\n");
    printf("5. Precargar datos\n");
    printf("6. Salir\n");
    printf("Elige una opcion: ");
}

int main() {
    inicializarTabla();
    int opcion;
    int precargaRealizada = 0;

    do {
        mostrarMenu();
        scanf("%d", &opcion);
        getchar(); // Limpiar el buffer

        if (opcion == 1) {
            char nombre[50], id[20], vehiculoNombre[50], matricula[20];
            printf("Introduce nombre: ");
            gets(nombre);
            printf("Introduce ID (DNI): ");
            gets(id);
            printf("Introduce nombre del vehiculo: ");
            gets(vehiculoNombre);
            printf("Introduce matricula: ");
            gets(matricula);
            insertarVehiculo(nombre, id, vehiculoNombre, matricula);
        } else if (opcion == 2) {
            mostrarClientes();
        } else if (opcion == 3) {
            char id[20];
            printf("Introduce ID (DNI): ");
            gets(id);
            buscarClientePorID(id);
        } else if (opcion == 4) {
            guardarEnFichero();
        } else if (opcion == 5) {
            if (!precargaRealizada) {
                precargarDatos();
                precargaRealizada = 1;
            } else {
                printf("La precarga de datos ya se ha realizado.\n");
            }
        }
    } while (opcion != 6);

    return 0;
}
