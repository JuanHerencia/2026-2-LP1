#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 30

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int stocks[MAX_PRODUCTOS];
    int numProductos = 0;

    printf("--- Gestión de Inventario ---\n");

    // Ingreso de datos usando arreglos y cadenas
    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        printf("Ingrese nombre del producto %d (o 'FIN' para salir): ", i + 1);
        scanf("%s", nombres[i]);
        
        if (strcmp(nombres[i], "FIN") == 0) {
            break;
        }
        
        printf("Ingrese stock: ");
        scanf("%d", &stocks[i]);
        numProductos++;
    }

    // Listado y búsqueda simple
    printf("\n--- Listado de Inventario ---\n");
    for (int i = 0; i < numProductos; i++) {
        printf("Producto: %-15s | Stock: %d\n", nombres[i], stocks[i]);
    }

    // Ejemplo de uso de strlen y strcmp para buscar un producto específico
    char buscar[MAX_NOMBRE];
    printf("\nIngrese producto a buscar: ");
    scanf("%s", buscar);

    int encontrado = 0;
    for (int i = 0; i < numProductos; i++) {
        // Comparación de cadenas
        if (strcmp(nombres[i], buscar) == 0) {
            printf("Encontrado: %s con %d unidades (Longitud nombre: %lu)\n", 
                   nombres[i], stocks[i], strlen(nombres[i]));
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) printf("Producto no encontrado.\n");

    return 0;
}