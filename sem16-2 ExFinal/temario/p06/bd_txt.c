#include <stdio.h>
#include <string.h>

typedef struct {
    int codigo;
    char descripcion[50];
    int stock;
} Articulo;

int main() {
    FILE *db;
    Articulo art;

    // Simulamos que el archivo "db_export.txt" viene de una base de datos
    // con un formato específico: CODIGO|DESCRIPCION|STOCK
    db = fopen("db_export.txt", "w");
    fprintf(db, "101|Teclado Mecanico|50\n");
    fprintf(db, "102|Mouse Inalambrico|120\n");
    fprintf(db, "103|Monitor 24 Pulgadas|15\n");
    fclose(db);

    // Lectura del archivo (simulando acceso a datos de BD)
    db = fopen("db_export.txt", "r");
    if (db == NULL) { printf("Error de conexion a datos.\n"); return 1; }

    printf("--- Reporte de Base de Datos ---\n");
    printf("%-10s %-25s %-10s\n", "CODIGO", "DESCRIPCION", "STOCK");
    
    // Lectura con formato específico (delimitador |)
    while (fscanf(db, "%d|%[^|]|%d\n", &art.codigo, art.descripcion, &art.stock) == 3) {
        printf("%-10d %-25s %-10d\n", art.codigo, art.descripcion, art.stock);
    }
    
    fclose(db);
    return 0;
}