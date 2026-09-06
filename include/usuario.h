#ifndef USUARIO_H
#define USUARIO_H
#include <stdio.h>
#include <string.h>
#include "config.h"

/**
 * @struct Usuario
 * @brief Estructura que representa un usuario.
*/
typedef struct {
    int identificador;
    char *nombre;
    char *direccion;
} Usuario;

/**
 * @struct Usuarios
 * @brief Estructura que almacena a todos los usuarios.
*/
typedef struct {
    Usuario *lista;
    size_t cantidad_usuarios;
    size_t capacidad_inicial;
} Usuarios;


#endif