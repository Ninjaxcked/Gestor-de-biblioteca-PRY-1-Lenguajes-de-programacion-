#include "../include/usuario.h"
#include "../include/config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/**
 * @struct iniciar_usuario
 * @brief Funcion que retorna un struct Usuario.
*/

Usuario iniciar_usuario(){
    Usuario u;
    u.nombre = NULL;
    u.direccion = NULL;
    return u;
}

Usuarios iniciar_usuarios(){
    Usuarios us;
    us.capacidad_inicial = 2;
    us.cantidad_usuarios = 0;
    us.lista = malloc(us.capacidad_inicial* sizeof(Usuario));
    return us;
}

void crear_usuario(Usuario *u, Usuarios *us, char *nombre, char *direccion) {
    u->nombre = malloc((strlen(nombre) + 1)*sizeof(char));
    u->direccion = malloc((strlen(direccion) + 1)*sizeof(char));
    strcpy(u->nombre, nombre);
    strcpy(u->direccion, direccion);
    u->identificador = us->cantidad_usuarios + 1;
    
    if(us->cantidad_usuarios == us->capacidad_inicial) {
        us->capacidad_inicial *= 5;
        us->lista = realloc(us->lista, us->capacidad_inicial * sizeof(Usuario));
    }
    us->lista[us->cantidad_usuarios] = *u;
    us->cantidad_usuarios = us->cantidad_usuarios + 1;
}

void mostrar_usuarios(Usuarios *us) {
    for (int i=0; i < (us->cantidad_usuarios); i++) {
        printf("%s\n", us->lista[i].nombre);
        printf("%s\n", us->lista[i].direccion);
    }
}

void liberar_usuario(Usuario *u) {
    free(u->nombre);
    free(u->direccion);
}

void liberar_usuarios(Usuarios *us) {
    for (int i = 0; i < us->cantidad_usuarios; i++) {
        liberar_usuario(&us->lista[i]);
    }
    free(us->lista);
}

int main() {
    Usuario usuario = iniciar_usuario();
    Usuarios usuarios = iniciar_usuarios();
    iniciar_usuario();
    iniciar_usuarios();
    crear_usuario(&usuario, &usuarios, "Juan", "Calle 123");
    crear_usuario(&usuario, &usuarios, "PEPE", "PE_PE");
    mostrar_usuarios(&usuarios);
    liberar_usuario(&usuario);
    liberar_usuarios(&usuarios);
    iniciar_usuario();
    iniciar_usuarios();
    return 0;
}