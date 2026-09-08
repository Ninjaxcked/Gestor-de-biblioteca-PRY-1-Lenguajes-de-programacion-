#include "usuario.h"
#include "usuarios.h";
#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Usuarios {
    Usuario *lista;
    size_t cantidad_usuarios;
    size_t capacidad_inicial;
};

Usuarios *iniciar_usuarios(void) {
    Usuarios *us = malloc(sizeof(Usuarios));
    if (us == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }

    us->capacidad_inicial = BUFFER_INICIAL;
    us->cantidad_usuarios = 0;
    us->lista = malloc(us->capacidad_inicial * sizeof(Usuario));
    if (us->lista == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }

    return us;
}

void crear_usuario(Usuarios *us, char *nombre, char *direccion) {
    if (us->cantidad_usuarios == us->capacidad_inicial) {
        us->capacidad_inicial *= 2;
        us->lista = realloc(us->lista, us->capacidad_inicial * sizeof(Usuario));
        if (us->lista == NULL) {
            fprintf(stderr, "Error: no se pudo reservar memoria.\n");
            exit(EXIT_FAILURE);
        }
    }

    Usuario *nuevo = &us->lista[us->cantidad_usuarios];
    nuevo->nombre = malloc(strlen(nombre) + 1);
    nuevo->direccion = malloc(strlen(direccion) + 1);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->direccion, direccion);
    nuevo->identificador = us->cantidad_usuarios + 1;

    us->cantidad_usuarios++;
}

void mostrar_usuarios(const Usuarios *us) {
    for (size_t i = 0; i < us->cantidad_usuarios; i++) {
        printf("%s\n", us->lista[i].nombre);
        printf("%s\n", us->lista[i].direccion);
    }
}

void liberar_usuarios(Usuarios *us) {
    for (size_t i = 0; i < us->cantidad_usuarios; i++) {
        free(us->lista[i].nombre);
        free(us->lista[i].direccion);
    }
    free(us->lista);
    free(us);
}