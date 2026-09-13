#ifndef ESTADISTICA_H
#define ESTADISTICA_H
#include "prestamos.h"
#include "catalogo.h"


/**
 * @brief busca en memoria todos los pretamos realizados, 
 * comparandolos entre ellos para encontrar el top 3 de 
 * producciones mas prestadas
 * 
 * @param pre 
 * @param cat 
 */
 
void estadistica_top_producciones(const Prestamos *pre, const Catalogo *cat);

/**
 * @brief busca en memoria entre todos los usuario, comparandolos 
 * entre ellos para encontrar el top 3 de usuarios con mas prestamos
 * 
 * @param pre 
 */

void estadistica_top_usuarios(const Prestamos *pre);

/**
 * @brief busca en memoria todos los registros de los prestamos y calcula 
 * los periodos de la forma Año-mes en los que mas se ha recaudado para 
 * poder mostrarlos directamente en terminal por medio de la
 * función: printf().
 * 
 * @param pre 
 */

void estadistica_top_meses_recaudado(const Prestamos *pre);


#endif