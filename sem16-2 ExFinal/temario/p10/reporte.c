/**
 * @file ventas.c
 * @brief Sistema de análisis de ventas de artefactos (2022-2026) y pronóstico 2027.
 * @details Combina temas 4, 5, 6 y 7 del temario.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ===================== CONSTANTES ===================== */
#define ANIOS        5
#define MESES        12
#define PRODUCTOS    5
#define MAX_NOMBRE   30

/* ===================== TIPOS DE DATOS (TEMA 6) ===================== */
typedef struct {
    char nombre[MAX_NOMBRE];
    float ventas[MESES];   // Ventas en miles de soles por mes
    float totalAnual;      // Resumen anual (suma de los 12 meses)
} Producto;

typedef struct {
    int anio;
    Producto productos[PRODUCTOS];
    float totalAnio;
} AnioVentas;

/* ===================== PROTOTIPOS (TEMA 4) ===================== */
void generarDatos(AnioVentas datos[], int anioBase);
void guardarTabla(AnioVentas *anio, const char *nombreArchivo);
void mostrarTabla(AnioVentas *anio);
int  buscarProducto(AnioVentas *anio, const char *nombre);
void listarVentasProducto(AnioVentas datos[], const char *nombreProducto);
void mejorVentaProducto(AnioVentas datos[], const char *nombreProducto);
void peorVentaProducto(AnioVentas datos[], const char *nombreProducto);
void mejorVentaGlobal(AnioVentas datos[]);

/* ===================== LISTA SIMPLE PARA PRONÓSTICO (TEMA 7) ===================== */
typedef struct NodoPronostico {
    char nombreProducto[MAX_NOMBRE];
    float promedioMensual;
    float proyeccion2027;
    struct NodoPronostico *siguiente;
} NodoPronostico;

NodoPronostico* insertarOrdenado(NodoPronostico *cabeza, char *nombre, float proy);
void mostrarPronostico(NodoPronostico *cabeza);
void liberarLista(NodoPronostico *cabeza);
void pronosticar2027(AnioVentas datos[]);

/* ===================== MAIN ===================== */
int main() {
    AnioVentas historial[ANIOS];
    char nombresProductos[PRODUCTOS][MAX_NOMBRE] = {
        "Televisor", "Cocina", "Refrigerador", "Ventilador", "Laptop"
    };
    int anioBase = 2022;
    int opcion;
    char productoBuscar[MAX_NOMBRE];

    srand((unsigned)time(NULL));

    /* 1. Generar datos aleatorios para 5 años */
    generarDatos(historial, anioBase);

    /* 2. Guardar cada año en un archivo de texto (nombre = año) */
    for (int i = 0; i < ANIOS; i++) {
        char nombreArchivo[20];
        sprintf(nombreArchivo, "%d.txt", historial[i].anio);
        guardarTabla(&historial[i], nombreArchivo);
    }
    printf(">> Archivos generados: 2022.txt ... 2026.txt\n\n");

    /* 3. Menú de opciones */
    do {
        printf("\n========== MENU DE ANALISIS ==========\n");
        printf("1. Listar ventas por producto\n");
        printf("2. Mejor venta de un producto (mes/anio)\n");
        printf("3. Peor venta de un producto (mes/anio)\n");
        printf("4. Mejor venta anual global\n");
        printf("5. Pronostico 2027\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Producto (Televisor/Cocina/Refrigerador/Ventilador/Laptop): ");
                scanf("%s", productoBuscar);
                listarVentasProducto(historial, productoBuscar);
                break;
            case 2:
                printf("Producto: ");
                scanf("%s", productoBuscar);
                mejorVentaProducto(historial, productoBuscar);
                break;
            case 3:
                printf("Producto: ");
                scanf("%s", productoBuscar);
                peorVentaProducto(historial, productoBuscar);
                break;
            case 4:
                mejorVentaGlobal(historial);
                break;
            case 5:
                pronosticar2027(historial);
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }
    } while (opcion != 0);

    return 0;
}

/* ===================== IMPLEMENTACIÓN DE FUNCIONES (TEMA 4) ===================== */

/**
 * @brief Genera ventas aleatorias (en miles de soles) entre 10 y 200.
 */
void generarDatos(AnioVentas datos[], int anioBase) {
    char nombres[PRODUCTOS][MAX_NOMBRE] = {
        "Televisor", "Cocina", "Refrigerador", "Ventilador", "Laptop"
    };

    for (int a = 0; a < ANIOS; a++) {
        datos[a].anio = anioBase + a;
        datos[a].totalAnio = 0.0;

        for (int p = 0; p < PRODUCTOS; p++) {
            strcpy(datos[a].productos[p].nombre, nombres[p]);
            datos[a].productos[p].totalAnual = 0.0;

            for (int m = 0; m < MESES; m++) {
                // Ventas aleatorias entre 10.0 y 200.0 miles de soles
                float venta = 10.0 + (rand() % 19000) / 100.0;
                datos[a].productos[p].ventas[m] = venta;
                datos[a].productos[p].totalAnual += venta;
            }
            datos[a].totalAnio += datos[a].productos[p].totalAnual;
        }
    }
}

/**
 * @brief Guarda la tabla (productos x meses) en un archivo de texto.
 */
void guardarTabla(AnioVentas *anio, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "w");
    if (f == NULL) {
        printf("Error: no se pudo crear %s\n", nombreArchivo);
        return;
    }

    fprintf(f, "=== VENTAS DEL ANIO %d (en miles de soles) ===\n", anio->anio);
    fprintf(f, "%-15s", "PRODUCTO");
    for (int m = 0; m < MESES; m++) {
        fprintf(f, "M%-2d    ", m + 1);
    }
    fprintf(f, "TOTAL\n");

    for (int p = 0; p < PRODUCTOS; p++) {
        fprintf(f, "%-15s", anio->productos[p].nombre);
        for (int m = 0; m < MESES; m++) {
            fprintf(f, "%-6.2f ", anio->productos[p].ventas[m]);
        }
        fprintf(f, "%.2f\n", anio->productos[p].totalAnual);
    }
    fprintf(f, "\nTOTAL ANUAL: %.2f\n", anio->totalAnio);
    fclose(f);
}

/**
 * @brief Muestra la tabla de un año en consola (opcional).
 */
void mostrarTabla(AnioVentas *anio) {
    printf("\n=== VENTAS DEL ANIO %d (miles de soles) ===\n", anio->anio);
    printf("%-15s", "PRODUCTO");
    for (int m = 0; m < MESES; m++) printf("M%-2d   ", m + 1);
    printf("TOTAL\n");
    for (int p = 0; p < PRODUCTOS; p++) {
        printf("%-15s", anio->productos[p].nombre);
        for (int m = 0; m < MESES; m++)
            printf("%-6.2f", anio->productos[p].ventas[m]);
        printf("%.2f\n", anio->productos[p].totalAnual);
    }
}

/**
 * @brief Busca el índice de un producto en un año. Retorna -1 si no existe.
 */
int buscarProducto(AnioVentas *anio, const char *nombre) {
    for (int p = 0; p < PRODUCTOS; p++) {
        if (strcmp(anio->productos[p].nombre, nombre) == 0)
            return p;
    }
    return -1;
}

/* ===================== OPCIÓN 1: LISTAR VENTAS ===================== */
void listarVentasProducto(AnioVentas datos[], const char *nombreProducto) {
    printf("\n--- Ventas de '%s' por anio y mes ---\n", nombreProducto);
    printf("%-6s", "ANIO");
    for (int m = 0; m < MESES; m++) printf("M%-2d   ", m + 1);
    printf("\n");

    int encontrado = 0;
    for (int a = 0; a < ANIOS; a++) {
        int idx = buscarProducto(&datos[a], nombreProducto);
        if (idx == -1) continue;
        encontrado = 1;
        printf("%-6d", datos[a].anio);
        for (int m = 0; m < MESES; m++)
            printf("%-6.2f", datos[a].productos[idx].ventas[m]);
        printf("\n");
    }
    if (!encontrado) printf("Producto no encontrado.\n");
}

/* ===================== OPCIÓN 2: MEJOR VENTA ===================== */
void mejorVentaProducto(AnioVentas datos[], const char *nombreProducto) {
    float maxVenta = -1.0;
    int maxAnio = 0, maxMes = -1;

    for (int a = 0; a < ANIOS; a++) {
        int idx = buscarProducto(&datos[a], nombreProducto);
        if (idx == -1) continue;
        for (int m = 0; m < MESES; m++) {
            if (datos[a].productos[idx].ventas[m] > maxVenta) {
                maxVenta = datos[a].productos[idx].ventas[m];
                maxAnio = datos[a].anio;
                maxMes = m + 1;
            }
        }
    }

    if (maxMes == -1)
        printf("Producto no encontrado.\n");
    else
        printf(">> Mejor venta de '%s': %.2f mil soles en %02d/%d\n",
               nombreProducto, maxVenta, maxMes, maxAnio);
}

/* ===================== OPCIÓN 3: PEOR VENTA ===================== */
void peorVentaProducto(AnioVentas datos[], const char *nombreProducto) {
    float minVenta = 1e9;
    int minAnio = 0, minMes = -1;

    for (int a = 0; a < ANIOS; a++) {
        int idx = buscarProducto(&datos[a], nombreProducto);
        if (idx == -1) continue;
        for (int m = 0; m < MESES; m++) {
            if (datos[a].productos[idx].ventas[m] < minVenta) {
                minVenta = datos[a].productos[idx].ventas[m];
                minAnio = datos[a].anio;
                minMes = m + 1;
            }
        }
    }

    if (minMes == -1)
        printf("Producto no encontrado.\n");
    else
        printf(">> Peor venta de '%s': %.2f mil soles en %02d/%d\n",
               nombreProducto, minVenta, minMes, minAnio);
}

/* ===================== OPCIÓN 4: MEJOR VENTA ANUAL GLOBAL ===================== */
void mejorVentaGlobal(AnioVentas datos[]) {
    int mejorAnio = datos[0].anio;
    float mejorTotal = datos[0].totalAnio;

    for (int a = 1; a < ANIOS; a++) {
        if (datos[a].totalAnio > mejorTotal) {
            mejorTotal = datos[a].totalAnio;
            mejorAnio = datos[a].anio;
        }
    }
    printf(">> El anio con mayor venta global fue %d con %.2f mil soles.\n",
           mejorAnio, mejorTotal);
}

/* ===================== LISTA SIMPLE: INSERCIÓN ORDENADA ===================== */
NodoPronostico* insertarOrdenado(NodoPronostico *cabeza, char *nombre, float proy) {
    NodoPronostico *nuevo = (NodoPronostico*)malloc(sizeof(NodoPronostico));
    if (nuevo == NULL) return cabeza;
    strcpy(nuevo->nombreProducto, nombre);
    nuevo->proyeccion2027 = proy;
    nuevo->siguiente = NULL;

    // Inserción ordenada descendente (mayor proyección primero)
    if (cabeza == NULL || proy > cabeza->proyeccion2027) {
        nuevo->siguiente = cabeza;
        return nuevo;
    }
    NodoPronostico *actual = cabeza;
    while (actual->siguiente != NULL && actual->siguiente->proyeccion2027 >= proy) {
        actual = actual->siguiente;
    }
    nuevo->siguiente = actual->siguiente;
    actual->siguiente = nuevo;
    return cabeza;
}

/* ===================== OPCIÓN 5: PRONÓSTICO 2027 ===================== */
void pronosticar2027(AnioVentas datos[]) {
    /* Estrategia: promedio mensual de los últimos 5 años * 12 meses */
    NodoPronostico *lista = NULL;
    char nombres[PRODUCTOS][MAX_NOMBRE] = {
        "Televisor", "Cocina", "Refrigerador", "Ventilador", "Laptop"
    };

    for (int p = 0; p < PRODUCTOS; p++) {
        float sumaTotal = 0.0;
        for (int a = 0; a < ANIOS; a++) {
            int idx = buscarProducto(&datos[a], nombres[p]);
            if (idx != -1)
                sumaTotal += datos[a].productos[idx].totalAnual;
        }
        float promedioAnual = sumaTotal / ANIOS;
        // Proyección simple: promedio anual * 1.05 (5% de crecimiento)
        float proyeccion = promedioAnual * 1.05;
        lista = insertarOrdenado(lista, nombres[p], proyeccion);
    }

    printf("\n--- PRONOSTICO DE VENTAS 2027 (miles de soles) ---\n");
    mostrarPronostico(lista);
    printf("\n>> El producto con mayor potencial para 2027 es: %s\n",
           lista->nombreProducto);

    liberarLista(lista);
}

void mostrarPronostico(NodoPronostico *cabeza) {
    NodoPronostico *actual = cabeza;
    int ranking = 1;
    while (actual != NULL) {
        printf("%d) %-15s -> %.2f\n", ranking++, actual->nombreProducto,
               actual->proyeccion2027);
        actual = actual->siguiente;
    }
}

void liberarLista(NodoPronostico *cabeza) {
    while (cabeza != NULL) {
        NodoPronostico *tmp = cabeza;
        cabeza = cabeza->siguiente;
        free(tmp);
    }
}