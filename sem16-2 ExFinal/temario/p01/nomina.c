#include "nomina.h"

// Definición de la variable global
float IVA_GLOBAL = 0.16; // 16%

// Función con paso por valor
float calcularSalarioNeto(float salarioBase, int horasExtra) {
    float pagoExtra = horasExtra * 150.0; // Pago por hora extra
    float bruto = salarioBase + pagoExtra;
    // Retorno del cálculo (paso por valor, no modifica las variables originales)
    return bruto * (1.0 - IVA_GLOBAL); 
}

float calcularPromedioSalarios(float *salarios, int cantidad) {
    if (cantidad == 0) return 0.0;
    float suma = 0.0; // Variable local
    for (int i = 0; i < cantidad; i++) {
        suma += salarios[i];
    }
    return suma / cantidad;
}