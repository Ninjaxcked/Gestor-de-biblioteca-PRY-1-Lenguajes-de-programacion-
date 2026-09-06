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

Catalogo iniciar_catalogo() {
    Catalogo catalogo;
    catalogo.nombre = NULL;
    catalogo.autor = NULL;
    catalogo.anio = NULL;
    catalogo.genero = NULL;
    catalogo.resumen = NULL;
    catalogo.cantidad = 0;
    return catalogo;
}

Catalogo crear_catalogo(FILE *archivo) {
    Catalogo catalogo = iniciar_catalogo();
    char *linea = leer_linea(archivo);
    if (linea == NULL) return catalogo;
    
    char *token = strtok(linea, "#");

    if (token != NULL) {
        catalogo.nombre = strdup(token);
        token = strtok(NULL, "#");
    }
    if (token != NULL) {
        catalogo.autor = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        catalogo.anio = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        catalogo.genero = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        catalogo.resumen = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        catalogo.cantidad = atoi(token);
    }
    
    free(linea);
    return catalogo;
     
}

void mostrar_catalogo(Catalogo catalogo) {
    printf("%s\n", catalogo.nombre);
    printf("%s\n", catalogo.autor);
    printf("%s\n", catalogo.anio);
    printf("%s\n", catalogo.genero);
    printf("%s\n", catalogo.resumen);
    printf("%d\n", catalogo.cantidad);
}

int main() {
    char *ruta = "../data/catalogo.txt";
    
    if (validar_datos(ruta) == 0) {
        printf("Procesando..\n");
        FILE *archivo = fopen(ruta, "r"); 
        Catalogo lib1 = crear_catalogo(archivo);
        Catalogo lib2 = crear_catalogo(archivo);
        Catalogo lib3 = crear_catalogo(archivo);
        mostrar_catalogo(lib1);
        mostrar_catalogo(lib2);
        mostrar_catalogo(lib3);
        fclose(archivo);
        
    } else {
        printf("Datos inválidos\n");
    }
    return 0;
}