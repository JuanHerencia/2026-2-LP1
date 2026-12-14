#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int dia, mes, anio;
} Fecha;

typedef struct {
    int idProducto;
    char nombre[30];
    float precio;
} Producto;

typedef struct {
    int idVenta;
    Fecha fechaVenta;
    Producto productoVendido; // Estructura anidada
    int cantidad;
} Venta;

int main() {
    // Creación de estructura compleja usando punteros
    Venta *miVenta = (Venta *)malloc(sizeof(Venta));
    if (miVenta == NULL) return 1;

    // Asignación de datos
    miVenta->idVenta = 101;
    miVenta->fechaVenta.dia = 15;
    miVenta->fechaVenta.mes = 10;
    miVenta->fechaVenta.anio = 2023;
    
    miVenta->productoVendido.idProducto = 55;
    strcpy(miVenta->productoVendido.nombre, "Laptop");
    miVenta->productoVendido.precio = 1200.50;
    miVenta->cantidad = 2;

    // Logging estructurado simple (salida a consola y archivo)
    FILE *log = fopen("registro_ventas.txt", "a");
    if (log != NULL) {
        fprintf(log, "[LOG] Venta ID: %d | Fecha: %02d/%02d/%d | Producto: %s | Total: %.2f\n",
                miVenta->idVenta, miVenta->fechaVenta.dia, miVenta->fechaVenta.mes, 
                miVenta->fechaVenta.anio, miVenta->productoVendido.nombre, 
                miVenta->productoVendido.precio * miVenta->cantidad);
        fclose(log);
    }

    printf("Venta registrada: %s x%d el %02d/%02d/%d\n", 
           miVenta->productoVendido.nombre, miVenta->cantidad,
           miVenta->fechaVenta.dia, miVenta->fechaVenta.mes, miVenta->fechaVenta.anio);

    free(miVenta); // Liberar memoria
    return 0;
}