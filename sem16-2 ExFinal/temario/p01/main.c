#include <stdio.h>
#include "nomina.h"

int main() {
    // Datos de entrada
    float salarioBase = 5000.0;
    int horasExtra = 10;
    
    // Llamada a función con paso por valor
    float neto = calcularSalarioNeto(salarioBase, horasExtra);
    
    printf("--- Sistema de Nómina ---\n");
    printf("Salario Base: %.2f\n", salarioBase);
    printf("Horas Extra: %d\n", horasExtra);
    printf("Salario Neto (con IVA global %.2f): %.2f\n", IVA_GLOBAL, neto);
    
    // Uso de arreglo y función con punteros
    float salariosEquipo[3] = {4500.0, 5200.0, 6100.0};
    float promedio = calcularPromedioSalarios(salariosEquipo, 3);
    printf("Promedio de salarios del equipo: %.2f\n", promedio);
    
    return 0;
}