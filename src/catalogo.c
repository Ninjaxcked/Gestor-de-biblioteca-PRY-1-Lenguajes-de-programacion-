#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/cJSON.h"
#include "../include/config.h"
#include "../include/catalogo.h"

typedef struct {
    Produccion *producciones;
    size_t capacidad_inicial;
    size_t cantidad_producciones;
    // size_t cantidad_producciones;
} Catalogo;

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
        printf("Error, la cantidad de separadores debe ser múltiplo de 5 %d\n", separadores);
        free(linea);
        fclose(archivo);
        return 1;
    }

    free(linea);
    fclose(archivo);
    // Implementation for validating catalog data
    return 0;
}

Produccion *iniciar_produccion() {
    Produccion *produccion = malloc(sizeof(Produccion));
    if (produccion == NULL) return NULL;

    produccion->nombre = NULL;
    produccion->autor = NULL;
    produccion->anioPublicacion = 0;
    produccion->genero = NULL;
    produccion->resumen = NULL;
    produccion->cantidadEjemplares = 0;
    return produccion;
}

Ejemplar *iniciar_ejemplar() {
    Ejemplar *ejemplar = malloc(sizeof(Ejemplar));
    if (ejemplar == NULL) return NULL;

    ejemplar->identificador = NULL;
    ejemplar->disponible = 1;
    return ejemplar;
}

void mostrar_produccion(Produccion *produccion) {
    printf("%s\n", produccion->nombre);
    printf("%s\n", produccion->autor);
    printf("%d\n", produccion->anioPublicacion);
    printf("%s\n", produccion->genero);
    printf("%s\n", produccion->resumen);
    printf("%d\n", produccion->cantidadEjemplares);
}

void mostrar_ejemplar(Ejemplar ejemplar) {
    printf("ID: %s\n", ejemplar.identificador);
    printf("DISPONIBLE: %d\n", ejemplar.disponible);
}

void mostrar_ejemplares(Produccion *produccion) {
    printf("produccion: %s Cantidad: %d\n", produccion->nombre, produccion->cantidadEjemplares);
    for(int i = 0; i < produccion->cantidadEjemplares; i++) {
        mostrar_ejemplar(produccion->ejemplares[i]);
    }
}

void crear_ejemplar(Produccion *produccion, int indice, char *id) {
    Ejemplar *ejemplar = iniciar_ejemplar();
    if (ejemplar == NULL) return;
    
    int numero = rand() % (produccion->cantidadEjemplares*BUFFER_INICIAL) + 1;
    
    // ...
    ejemplar->disponible = 1;
    ejemplar->identificador = malloc(30*sizeof(char));
    if (ejemplar->identificador == NULL) {
        free(ejemplar);
        return;
    }
    snprintf(id, 20, "%d", numero);
    snprintf(ejemplar->identificador, 30, "LIB - %s", id);
    produccion->ejemplares[indice] = *ejemplar;
    free(ejemplar);
}

void asignar_ejemplar(Produccion *produccion) {
    produccion->ejemplares = malloc(
        produccion->cantidadEjemplares * sizeof(Ejemplar)
    );
    if (produccion->ejemplares == NULL) return;
    char *id = malloc(BUFFER_INICIAL*sizeof(char));
    if (id == NULL) {
        printf("Fallo memoria de id");
        free(produccion->ejemplares);
        produccion->ejemplares = NULL;
        return;
    }

    for(int i = 0; i < (produccion->cantidadEjemplares); i++) {
        crear_ejemplar(produccion, i, id);
    }

    free(id);
}


void liberar_produccion(Produccion *produccion) {
    if (produccion == NULL) return;
    
    for(int i = 0; i < produccion->cantidadEjemplares; i++) {
        free(produccion->ejemplares[i].identificador);
    }

    //free(produccion->ejemplares);
    free(produccion->ejemplares);
    free(produccion->resumen);
    free(produccion->nombre);
    free(produccion->autor);
    free(produccion);

}

Produccion *crear_produccion(FILE *archivo) {
    Produccion *produccion = iniciar_produccion();
    char *linea = leer_linea(archivo);
    if (linea == NULL) return produccion;
    
    char *token = strtok(linea, "#");

    if (token != NULL) {
        produccion->nombre = strdup(token);
        token = strtok(NULL, "#");
    }
    if (token != NULL) {
        produccion->autor = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion->anioPublicacion = atoi(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion->genero = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion->resumen = strdup(token);
        token = strtok(NULL, "#");
    }

    if (token != NULL) {
        produccion->cantidadEjemplares = atoi(token);
    }
    
    asignar_ejemplar(produccion);
    free(linea);
    return produccion;
     
}

Catalogo *iniciar_catalogo() {
    Catalogo *catalogo = malloc(sizeof(Catalogo));
    if (catalogo == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }
    catalogo->producciones = malloc(sizeof(Produccion));
    if (catalogo->producciones == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }
    catalogo->capacidad_inicial = BUFFER_INICIAL;
    catalogo->cantidad_producciones = 0;
    return catalogo;
}

void liberar_catalogo(Catalogo *catalogo) {
    if (catalogo == NULL) return;
    for(int i = 0; i < catalogo->cantidad_producciones; i++) {
        liberar_producciones(catalogo->producciones[i]);
    }
    free(catalogo);
}

void crear_catalogo(Catalogo *catalogo, Produccion *produccion) {
    catalogo->producciones[catalogo->cantidad_producciones] = *produccion;
    if(catalogo->capacidad_inicial == 
        catalogo->cantidad_producciones) {
        catalogo->capacidad_inicial = catalogo->capacidad_inicial * sizeof(Catalogo);
        realloc(catalogo->producciones, catalogo->capacidad_inicial);
    }
    catalogo->cantidad_producciones++;
    //return catalogo;
}


void registrar_producciones() {
    FILE *archivo;
    char *info = malloc(BUFFER_INICIAL*sizeof(char));
    if (archivo = fopen("../data/catalogo.json", "r")) {
        int arch = fread(info, 1, sizeof(info), archivo); 
        fclose(archivo);
        cJSON *json = cJSON_Parse(info);
        if(json == NULL) {
            cJSON_Delete(json);
        }
        int largo = cJSON_GetArraySize(json);
        Catalogo *catalogo = malloc(largo*sizeof(Catalogo));
        catalogo->producciones = malloc(largo*sizeof(Produccion));
        
        for(int i = 0; i < largo; i++) {
            Produccion *produccion = iniciar_produccion();
            cJSON *json_produccion = cJSON_GetArrayItem(json, i);
            cJSON *nombre = cJSON_GetObjectItem(json_produccion, "nombre");
            cJSON *autor  = cJSON_GetObjectItem(json_produccion, "autor");
            cJSON *anioPublicacion = (cJSON_GetObjectItem(json_produccion, "nombre"));
            cJSON *genero = cJSON_GetObjectItem(json_produccion, "genero");
            cJSON *ejemplares = cJSON_GetObjectItem(json_produccion, "ejemplares");
            cJSON *cantidadEjemplares = cJSON_GetObjectItem(json_produccion, "cantidadEjemplares");
            for(int i = 0; i < cantidadEjemplares; i++) {
                Ejemplar *ejemplar = iniciar_ejemplar(produccion);
                cJSON *json_ejemplar = cJSON_GetArrayItem(ejemplares, i);
                cJSON *identificador = cJSON_GetObjectItem(json_ejemplar, "identificaro");
                cJSON *disponible = cJSON_GetObjectItem(json_ejemplar, "disponible");
                ejemplar->identificador = cJSON_GetStringValue(identificador);
                ejemplar->disponible = (int)cJSON_GetNumberValue(disponible);
                produccion->ejemplares[i] = *ejemplar;
            }
            produccion->nombre = cJSON_GetStringValue(nombre);
            produccion->autor  = cJSON_GetStringValue(autor);
            produccion->anioPublicacion = cJSON_GetStringValue(anioPublicacion);
            produccion->genero = cJSON_GetStringValue(genero);
            produccion->cantidadEjemplares = (int)cJSON_GetNumberValue(cantidadEjemplares);
            crear_catalogo(catalogo, produccion);
            //Nota: puede que cantidad_producciones 
            //y largo no tengan un contador sincronizado
            // catalogo->cantidad_producciones++;
            //catalogo->producciones[i] = *produccion;
            
        }
    }
}



int main() {
    char *ruta = "../data/catalogo.txt";
    
    if (validar_datos(ruta) == 0) {
        printf("Procesando..\n");
        FILE *archivo = fopen(ruta, "r"); 
        Produccion *lib1 = crear_produccion(archivo);
        Produccion *lib2 = crear_produccion(archivo);
        Produccion *lib3 = crear_produccion(archivo);
        mostrar_ejemplares(lib1);
        mostrar_ejemplares(lib2);
        mostrar_ejemplares(lib3);
        // mostrar_produccion(lib1);
        // mostrar_produccion(lib2);
        // mostrar_produccion(lib3);
        liberar_produccion(lib1);
        liberar_produccion(lib2);
        liberar_produccion(lib3);
        fclose(archivo);
        
    } else {
        printf("Datos inválidos\n");
    }
    return 0;
}