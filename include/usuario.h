#ifndef USUARIO_H
#define USUARIO_H

/**
 * @struct Usuario
 * @brief Estructura que representa un usuario.
*/
typedef struct {
    int identificador;
    char *nombre;
    char *direccion;
} Usuario;

#endif