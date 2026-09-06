#ifndef CATALOGO_H
#define CATALOGO_H
#include <stdio.h>

typedef struct {
    char *nombre;
    char *autor;
    char *anio;
    char *genero;
    char *resumen;
    int cantidad;
} Catalogo;

#endif // CATALOGO_H