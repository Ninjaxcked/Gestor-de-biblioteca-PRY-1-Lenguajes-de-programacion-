#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/config.h"
#include "../include/catalogo.h"

char *leer_linea(FILE *archivo) {
    char *linea = malloc(BUFFER_INICIAL);
    int buffer = BUFFER_INICIAL;
    int largo = 0;
    int c;

    if (linea == NULL) {
        printf("EEEEEEEEEEE");
        return NULL;
    }
    
    while((c = fgetc(archivo)) != '\n' && c != EOF) {//(c = fgetc(archivo)) != EOF) {
        if (largo+1 >= buffer) {
            buffer = buffer * 2;
            char *ptr = realloc(linea, buffer);
            if(ptr == NULL) {
                free(linea);
                printf("error\n");
                return NULL;
            }
            linea = ptr;
        }
        linea[largo++] = c;
    }

    //linea[largo++] = c;
    if (largo == 0 && c == EOF) {
        free(linea);
        printf("el largo no se sumo y encima ya se leyo todo el archivo, bien salada.\n");
        return NULL;
    }
    linea[largo] = '\0';
    return linea;
}

int contar_separadores(char *linea) {
    //printf("linea: %s", linea);
    int separadores = 0;
    while(*linea != '\0') {
        if (*linea == '#') {
            separadores++;
            //printf("c%",linea);
        }
        linea++;
    }
    return separadores;
}


int validar_datos(char* ruta) {

    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) {
        printf("Error, no se pudo abrir el archivo: %s\n", ruta);
        return 1;
    }

    char *linea = leer_linea(archivo); 
    //printf("%s", linea);
    
    if (linea == NULL) {
        printf("Error, no se pudo leer la linea\n");
        fclose(archivo);
        return 1;
    }

    int separadores = contar_separadores(linea);

    if (separadores == 0) {
        printf("Error, no se encontraron separadores en la linea\n");
        free(linea);
        fclose(archivo);
        return 1;
    }
    if (separadores%5 != 0) {
        printf("Error, la cantidad de separadores debe ser múltiplo de 5\n");
        free(linea);
        fclose(archivo);
        return 1;
    }

    free(linea);
    fclose(archivo);
    // Implementation for validating catalog data
    return 0;
}

Produccion iniciar_produccion() {
    Produccion produccion;
    produccion.nombre = NULL;
    produccion.autor = NULL;
    produccion.anioPublicacion = NULL;
    produccion.genero = NULL;
    produccion.resumen = NULL;
    produccion.cantidadEjemplares = 0;
    return produccion;
}

Ejemplar iniciar_ejemplar() {
    Ejemplar ejemplar;
    ejemplar.identificador = NULL;
    ejemplar.disponible = 1;
    return ejemplar;
}


Produccion crear_produccion(FILE *archivo) {
    Produccion produccion = iniciar_produccion();
    char *linea = leer_linea(archivo);
    if (linea == NULL) return Produccion;
    
    char *token = strtok(linea, "#");

    if (token != NULL) {
        produccion.nombre = strdup(token);
        token = strtok(NULL, "#");
    }
    if (token != NULL) {
        produccion.autor = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion.anioPublicacion = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion.genero = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion.resumen = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion.cantidadEjemplares = atoi(token);
    }
    
    free(linea);
    return produccion;
     
}

void mostrar_produccion(Produccion produccion) {
    printf("%s\n", produccion.nombre);
    printf("%s\n", produccion.autor);
    printf("%s\n", produccion.anioPublicacion);
    printf("%s\n", produccion.genero);
    printf("%s\n", produccion.resumen);
    printf("%d\n", produccion.cantidadEjemplares);
}



int main() {
    char *ruta = "../data/Produccion.txt";
    
    if (validar_datos(ruta) == 0) {
        printf("Procesando..\n");
        FILE *archivo = fopen(ruta, "r"); 
        Produccion lib1 = crear_produccion(archivo);
        Produccion lib2 = crear_produccion(archivo);
        Produccion lib3 = crear_produccion(archivo);
        mostrar_Produccion(lib1);
        mostrar_Produccion(lib2);
        mostrar_Produccion(lib3);
        fclose(archivo);
        
    } else {
        printf("Datos inválidos\n");
    }
    return 0;
}