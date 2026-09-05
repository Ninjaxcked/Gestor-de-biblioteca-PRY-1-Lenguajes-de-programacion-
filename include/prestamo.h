#ifndef PRESTAMO_H
#define PRESTAMO_H
#include <stddef.h>

/**
 * @enum EstadoPrestamo
 * @brief Posibles estados de un prestamo.
*/
typedef enum {
    PRESTAMO_ACTIVO,
    PRESTAMO_VENCIDO,
    PRESTAMO_FINALIZADO
} EstadoPrestamo;

/**
 * @struct Prestamo
 * @brief Representa un prestamo individual, con sus ejemplares asociados.
*/
typedef struct {
    int identificador;
    int idUsuario;
    char *fechaInicio;
    char *fechaEntrega;       /* fecha limite de devolucion */
    char *fechaDevolucion;    /* NULL si aun no se ha devuelto */
    EstadoPrestamo estado;
    char **idsEjemplares;
    size_t cantidadEjemplares;
    int entregaTardia;        /* 1 = si, 0 = no; valido solo si finalizado */
    float monto;              /* calculado al momento de la devolucion */
} Prestamo;

#endif