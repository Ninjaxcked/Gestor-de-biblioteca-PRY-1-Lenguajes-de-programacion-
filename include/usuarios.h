#ifndef USUARIOS_H
#define USUARIOS_H
#include <stddef.h>
#include "usuario.h"
#include "config.h"

/**
 * @struct Usuarios
 * @brief Coleccion de usuarios. Tipo opaco: main.c no ve sus campos
 * internos, solo usuarios.c conoce la definicion real.
*/
typedef struct Usuarios Usuarios;

/**
 * @brief Crea una coleccion de usuarios vacia, reservando memoria.
 * @return Puntero a la coleccion creada.
*/
Usuarios *iniciar_usuarios(void);

/**
 * @brief Agrega un usuario nuevo a la coleccion.
 * @param us Coleccion donde se agrega el usuario.
 * @param nombre Nombre del usuario (se copia internamente).
 * @param direccion Direccion del usuario (se copia internamente).
*/
void crear_usuario(Usuarios *us, char *nombre, char *direccion);

/**
 * @brief Imprime todos los usuarios de la coleccion.
 * @param us Coleccion a mostrar.
*/
void mostrar_usuarios(const Usuarios *us);

/**
 * @brief Libera toda la memoria asociada a la coleccion (usuarios y arreglo).
 * @param us Coleccion a liberar.
*/
void liberar_usuarios(Usuarios *us);

#endif