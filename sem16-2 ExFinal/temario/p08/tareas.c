#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarea {
    int id;
    char descripcion[100];
    struct Tarea *siguiente;
} Tarea;

// Insertar al final para mantener el orden
Tarea* agregarTarea(Tarea *cabeza, int id, char *desc) {
    Tarea *nueva = (Tarea*)malloc(sizeof(Tarea));
    nueva->id = id;
    strcpy(nueva->descripcion, desc);
    nueva->siguiente = NULL;
    
    if (cabeza == NULL) return nueva;
    
    Tarea *temp = cabeza;
    while (temp->siguiente != NULL) temp = temp->siguiente;
    temp->siguiente = nueva;
    return cabeza;
}

// Guardar lista en archivo de texto
void guardarArchivo(Tarea *cabeza, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) return;
    Tarea *actual = cabeza;
    while (actual != NULL) {
        fprintf(f, "%d|%s\n", actual->id, actual->descripcion);
        actual = actual->siguiente;
    }
    fclose(f);
}

// Cargar lista desde archivo de texto
Tarea* cargarArchivo(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return NULL;
    
    Tarea *cabeza = NULL;
    int id;
    char desc[100];
    
    // Formato de lectura: ID|Descripcion
    while (fscanf(f, "%d|%[^\n]\n", &id, desc) == 2) {
        cabeza = agregarTarea(cabeza, id, desc);
    }
    fclose(f);
    return cabeza;
}

void mostrar(Tarea *cabeza) {
    printf("--- Tareas Pendientes ---\n");
    Tarea *actual = cabeza;
    while (actual != NULL) {
        printf("[%d] %s\n", actual->id, actual->descripcion);
        actual = actual->siguiente;
    }
}

void liberar(Tarea *cabeza) {
    while (cabeza != NULL) {
        Tarea *temp = cabeza;
        cabeza = cabeza->siguiente;
        free(temp);
    }
}

int main() {
    // 1. Cargar desde archivo
    Tarea *lista = cargarArchivo("tareas.txt");
    
    // 2. Agregar nuevas tareas
    lista = agregarTarea(lista, 1, "Estudiar para el Examen Final de SW303-Lenguaje C");
    lista = agregarTarea(lista, 2, "Revisar y practicar los programas del temario de la semana 16");
    lista = agregarTarea(lista, 3, "Hacer modificaciones a los programas para reforzar conceptos");
    lista = agregarTarea(lista, 4, "Revisar los conceptos fundamentales de estructuras de datos y punteros en C");
    
    // 3. Mostrar
    mostrar(lista);
    
    // 4. Guardar en archivo
    guardarArchivo(lista, "tareas.txt");
    printf("\nTareas guardadas en 'tareas.txt'.\n");
    
    // 5. Liberar memoria
    liberar(lista);
    return 0;
}