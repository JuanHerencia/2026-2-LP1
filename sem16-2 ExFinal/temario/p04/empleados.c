#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char nombre[50];
    float salario;
} Empleado;

void ordenarEmpleados(Empleado emp[], int n) {
    // Método de la burbuja
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (emp[j].salario > emp[j+1].salario) {
                Empleado temp = emp[j];
                emp[j] = emp[j+1];
                emp[j+1] = temp;
            }
        }
    }
}

int main() {
    Empleado empleados[100];
    int numEmpleados = 0;
    FILE *archivo;

    // 1. Escribir datos en archivo de texto
    archivo = fopen("empleados.txt", "w");
    if (archivo == NULL) { printf("Error al crear archivo.\n"); return 1; }
    
    // Simulamos ingreso de datos
    fprintf(archivo, "3 Juan 3500.50\n");
    fprintf(archivo, "1 Maria 5000.00\n");
    fprintf(archivo, "2 Pedro 2800.75\n");
    fclose(archivo);

    // 2. Leer datos del archivo de texto
    archivo = fopen("empleados.txt", "r");
    if (archivo == NULL) { printf("Error al leer archivo.\n"); return 1; }

    while (fscanf(archivo, "%d %s %f", &empleados[numEmpleados].id, 
                  empleados[numEmpleados].nombre, &empleados[numEmpleados].salario) == 3) {
        numEmpleados++;
    }
    fclose(archivo);

    // 3. Ordenar usando burbuja (por salario)
    ordenarEmpleados(empleados, numEmpleados);

    // 4. Mostrar resultados ordenados
    printf("--- Empleados Ordenados por Salario ---\n");
    for (int i = 0; i < numEmpleados; i++) {
        printf("ID: %d | Nombre: %-10s | Salario: %.2f\n", 
               empleados[i].id, empleados[i].nombre, empleados[i].salario);
    }

    return 0;
}