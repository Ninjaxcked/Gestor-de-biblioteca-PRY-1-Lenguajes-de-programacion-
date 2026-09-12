#include "usuario.h"
#include "usuarios.h"
#include "config.h"
#include "cJSON.h"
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

int crear_usuario(Usuarios *us, int identificador, char *nombre, char *direccion) {
    if (usuarios_existe(us, identificador)) {
        return 0;
    }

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
    nuevo->identificador = identificador;

    us->cantidad_usuarios++;
    return 1;
}

void mostrar_usuarios(const Usuarios *us) {
    for (size_t i = 0; i < us->cantidad_usuarios; i++) {
        printf("%d | %s | %s\n", us->lista[i].identificador, us->lista[i].nombre, us->lista[i].direccion);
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

int usuarios_existe(const Usuarios *us, int idUsuario) {
    Usuario *fin = us->lista + us->cantidad_usuarios;
    for (Usuario *u = us->lista; u < fin; u++) {
        if (u->identificador == idUsuario) return 1;
    }
    return 0;
}

const char *usuarios_nombre(const Usuarios *us, int idUsuario) {
    Usuario *fin = us->lista + us->cantidad_usuarios;
    for (Usuario *u = us->lista; u < fin; u++) {
        if (u->identificador == idUsuario) return u->nombre;
    }
    return NULL;
}

void usuarios_guardar_json(const Usuarios *us, const char *ruta) {
    cJSON *arreglo = cJSON_CreateArray();

    Usuario *fin = us->lista + us->cantidad_usuarios;
    for (Usuario *u = us->lista; u < fin; u++) {
        cJSON *obj = cJSON_CreateObject();
        cJSON_AddNumberToObject(obj, "identificador", u->identificador);
        cJSON_AddStringToObject(obj, "nombre", u->nombre);
        cJSON_AddStringToObject(obj, "direccion", u->direccion);
        cJSON_AddItemToArray(arreglo, obj);
    }

    FILE *archivo = fopen(ruta, "w");
    if (archivo != NULL) {
        char *texto = cJSON_Print(arreglo);
        fputs(texto, archivo);
        free(texto);
        fclose(archivo);
    }
    cJSON_Delete(arreglo);
}

void usuarios_cargar_json(Usuarios *us, const char *ruta) {
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) return; /* no hay datos previos, se arranca vacio */

    fseek(archivo, 0, SEEK_END);
    long tamano = ftell(archivo);
    rewind(archivo);
    char *contenido = malloc(tamano + 1);
    size_t leidos = fread(contenido, 1, tamano, archivo);
    contenido[leidos] = '\0';
    fclose(archivo);

    cJSON *arreglo = cJSON_Parse(contenido);
    free(contenido);
    if (arreglo == NULL) return;

    int cantidad = cJSON_GetArraySize(arreglo);
    for (int i = 0; i < cantidad; i++) {
        cJSON *obj = cJSON_GetArrayItem(arreglo, i);
        cJSON *identificador = cJSON_GetObjectItem(obj, "identificador");
        cJSON *nombre = cJSON_GetObjectItem(obj, "nombre");
        cJSON *direccion = cJSON_GetObjectItem(obj, "direccion");
        crear_usuario(us, (int) cJSON_GetNumberValue(identificador),
                      cJSON_GetStringValue(nombre), cJSON_GetStringValue(direccion));
    }

    cJSON_Delete(arreglo);
}