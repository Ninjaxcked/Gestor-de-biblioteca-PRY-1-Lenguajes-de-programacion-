#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H
#include "prestamos.h"

/**
 * @brief Estadistica A: muestra el top 3 de producciones (por nombre)
 * mas prestadas, indicando la cantidad de prestamos de cada una.
 * @param pre Coleccion de prestamos sobre la que se calcula.
*/
void estadistica_top_producciones(const Prestamos *pre);

/**
 * @brief Estadistica B: muestra el top 3 de usuarios con mas prestamos,
 * indicando la cantidad de prestamos de cada uno.
 * @param pre Coleccion de prestamos sobre la que se calcula.
*/
void estadistica_top_usuarios(const Prestamos *pre);

/**
 * @brief Estadistica C: muestra el top 5 de mes-anio con mayor monto
 * recaudado, segun la fecha de inicio de cada prestamo.
 * @param pre Coleccion de prestamos sobre la que se calcula.
*/
void estadistica_top_meses_recaudado(const Prestamos *pre);

/* Nota: la estadistica D (genero con mas/menos prestamos) esta marcada
 * en rojo en el enunciado y se omite en esta implementacion. */

#endif