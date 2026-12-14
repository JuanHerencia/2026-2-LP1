#include <stdio.h>

#define DIAS 3
#define SENSORES 4

// Función que usa aritmética de punteros para recorrer una matriz
void analizarSensores(int (*matriz)[SENSORES], int dias) {
    printf("--- Análisis de Sensores ---\n");
    for (int i = 0; i < dias; i++) {
        int *fila = *(matriz + i); // Aritmética de punteros para obtener la fila
        printf("Día %d: ", i + 1);
        for (int j = 0; j < SENSORES; j++) {
            // Acceso a memoria usando aritmética de punteros
            printf("[%d] ", *(fila + j)); 
        }
        printf("\n");
    }
}

int main() {
    // Arreglo bidimensional (Matriz de temperaturas)
    int temperaturas[DIAS][SENSORES] = {
        {20, 22, 21, 23},
        {19, 21, 20, 22},
        {21, 23, 22, 24}
    };

    // Puntero básico a la matriz
    int (*ptrMatriz)[SENSORES] = temperaturas;

    // Llamada a función pasando el puntero
    analizarSensores(ptrMatriz, DIAS);

    // Acceso directo a una región de memoria específica
    printf("\nTemperatura del Día 2, Sensor 3 (índice 1,2): %d\n", *(*(ptrMatriz + 1) + 2));

    return 0;
}