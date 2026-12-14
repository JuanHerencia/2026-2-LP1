#ifndef NOMINA_H
#define NOMINA_H

// Variable global para el IVA (ejemplo de variable global)
extern float IVA_GLOBAL; 

/**
 * @brief Calcula el salario neto de un empleado.
 * @param salarioBase Salario bruto mensual.
 * @param horasExtra Cantidad de horas extra trabajadas.
 * @return Salario neto después de impuestos y bonos.
 */
float calcularSalarioNeto(float salarioBase, int horasExtra);

/**
 * @brief Calcula el promedio de un arreglo de salarios.
 * @param salarios Puntero al arreglo de salarios.
 * @param cantidad Número de empleados.
 * @return Promedio de los salarios.
 */
float calcularPromedioSalarios(float *salarios, int cantidad);

#endif