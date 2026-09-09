#ifndef ESTADISTICA_H
#define ESTADISTICA_H
#include "prestamos.h"
#include "catalogo.h"
void estadistica_top_producciones(const Prestamos *pre, const Catalogo *cat);
void estadistica_top_usuarios(const Prestamos *pre);
void estadistica_top_meses_recaudado(const Prestamos *pre);
#endif