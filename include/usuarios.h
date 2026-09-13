#ifndef USUARIOS_H
#define USUARIOS_H
#include <stddef.h>
#include "usuario.h"
#include "config.h"

/**
 * @struct Usuarios
 * @brief Coleccion de usuarios. Tipo opaco: main.c no ve sus campos
 * internos, solo usuario.c conoce la definicion real.
*/
typedef struct Usuarios Usuarios;

Usuarios *iniciar_usuarios(void);

/**
 * @brief Agrega un usuario nuevo a la coleccion, validando que el
 * identificador indicado no este ya en uso.
 * @return 1 si se agrego correctamente, 0 si el identificador ya existia.
*/
int crear_usuario(Usuarios *us, int identificador, char *nombre, char *direccion);

void mostrar_usuarios(const Usuarios *us);
void liberar_usuarios(Usuarios *us);

/**
 * @brief Indica si existe un usuario con el identificador dado.
*/
int usuarios_existe(const Usuarios *us, int idUsuario);

/**
 * @brief Devuelve el nombre del usuario con el identificador dado,
 * o NULL si no existe.
*/
const char *usuarios_nombre(const Usuarios *us, int idUsuario);

/**
 * @brief Guarda la coleccion completa de usuarios en un archivo json.
*/
void usuarios_guardar_json(const Usuarios *us, const char *ruta);

/**
 * @brief Carga usuarios guardados previamente desde un archivo json.
*/
void usuarios_cargar_json(Usuarios *us, const char *ruta);

#endif