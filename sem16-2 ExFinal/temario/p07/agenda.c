#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contacto {
    char nombre[50];
    char telefono[15];
    struct Contacto *siguiente;
} Contacto;

// Insertar al inicio
Contacto* insertar(Contacto *cabeza, char *nombre, char *telefono) {
    Contacto *nuevo = (Contacto*)malloc(sizeof(Contacto));
    if (nuevo == NULL) return cabeza;
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->telefono, telefono);
    nuevo->siguiente = cabeza;
    return nuevo;
}

// Listar
void listar(Contacto *cabeza) {
    printf("--- Lista de Contactos ---\n");
    Contacto *actual = cabeza;
    while (actual != NULL) {
        printf("Nombre: %-15s | Tel: %s\n", actual->nombre, actual->telefono);
        actual = actual->siguiente;
    }
}

// Consultar
void consultar(Contacto *cabeza, char *nombre) {
    Contacto *actual = cabeza;
    while (actual != NULL) {
        if (strcmp(actual->nombre, nombre) == 0) {
            printf("Encontrado: %s - %s\n", actual->nombre, actual->telefono);
            return;
        }
        actual = actual->siguiente;
    }
    printf("Contacto '%s' no encontrado.\n", nombre);
}

// Eliminar
Contacto* eliminar(Contacto *cabeza, char *nombre) {
    Contacto *actual = cabeza;
    Contacto *anterior = NULL;
    
    while (actual != NULL && strcmp(actual->nombre, nombre) != 0) {
        anterior = actual;
        actual = actual->siguiente;
    }
    
    if (actual == NULL) return cabeza; // No encontrado
    
    if (anterior == NULL) {
        cabeza = actual->siguiente; // Eliminar cabeza
    } else {
        anterior->siguiente = actual->siguiente;
    }
    free(actual);
    return cabeza;
}

// Liberar toda la memoria
void liberar(Contacto *cabeza) {
    Contacto *actual = cabeza;
    while (actual != NULL) {
        Contacto *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

int main() {
    Contacto *agenda = NULL;
    
    agenda = insertar(agenda, "Ana", "555-1234");
    agenda = insertar(agenda, "Luis", "555-5678");
    agenda = insertar(agenda, "Carlos", "555-9012");
    
    listar(agenda);
    consultar(agenda, "Luis");
    
    printf("\nEliminando a Ana...\n");
    agenda = eliminar(agenda, "Ana");
    listar(agenda);
    
    liberar(agenda); // Liberación de memoria
    return 0;
}