#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/cJSON.h"
#include "../include/config.h"
#include "../include/catalogo.h"

struct Catalogo {
    Produccion *producciones;
    size_t capacidad_inicial;
    size_t cantidad_producciones;
    // size_t cantidad_producciones;
};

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

void liberar_resto(Produccion *produccion) {
    if (produccion == NULL) return;
    
    for(int i = 0; i < produccion->cantidadEjemplares; i++) {
        free(produccion->ejemplares[i].identificador);
    }

    free(produccion->ejemplares);
    free(produccion->resumen);
    free(produccion->nombre);
    free(produccion->autor);
}

void liberar_produccion(Produccion *produccion) {
    liberar_resto(produccion);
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
    catalogo->capacidad_inicial = BUFFER_INICIAL;
    catalogo->producciones = malloc(catalogo->capacidad_inicial * sizeof(Produccion));
    if (catalogo->producciones == NULL) {
        fprintf(stderr, "Error: no se pudo reservar memoria.\n");
        exit(EXIT_FAILURE);
    }
    
    catalogo->cantidad_producciones = 0;
    return catalogo;
}

void liberar_catalogo(Catalogo *catalogo) {
    if (catalogo == NULL) return;
    for(int i = 0; i < catalogo->cantidad_producciones; i++) {
        liberar_resto(&catalogo->producciones[i]);
    }
    free(catalogo->producciones);
    free(catalogo);
}

void crear_catalogo(Catalogo *catalogo, Produccion *produccion) {
    
    if(catalogo->capacidad_inicial >= 
        catalogo->cantidad_producciones) {
        catalogo->capacidad_inicial *= 2;
        Produccion *temp = realloc(catalogo->producciones, catalogo->capacidad_inicial * sizeof(Produccion));
        if(temp == NULL) {
            fprintf(stderr, "no se amplio\n");
            return;
        }
        catalogo->producciones = temp;
    }
    catalogo->producciones[catalogo->cantidad_producciones] = *produccion;
    catalogo->cantidad_producciones++;
}

void json_catalogo(Catalogo* catalogo, char *info) {
    cJSON *json = cJSON_Parse(info);
    if(json == NULL) {
        return;
    }
    int largo = cJSON_GetArraySize(json);
        
    for(int i = 0; i < largo; i++) {
        Produccion *produccion = iniciar_produccion();
        cJSON *json_produccion = cJSON_GetArrayItem(json, i);

        cJSON *nombre = cJSON_GetObjectItem(json_produccion, "nombre");
        cJSON *autor  = cJSON_GetObjectItem(json_produccion, "autor");
        cJSON *anioPublicacion = cJSON_GetObjectItem(json_produccion, "anioPublicacion");
        cJSON *genero = cJSON_GetObjectItem(json_produccion, "genero");
        cJSON *resumen = cJSON_GetObjectItem(json_produccion, "resumen");
        cJSON *ejemplares = cJSON_GetObjectItem(json_produccion, "ejemplares");
        cJSON *cantidadEjemplares = cJSON_GetObjectItem(json_produccion, "cantidadEjemplares");

        int cant_ejemplares = (int)cJSON_GetNumberValue(cantidadEjemplares); 

        produccion->nombre = strdup(cJSON_GetStringValue(nombre));
        produccion->autor  = strdup(cJSON_GetStringValue(autor));
        produccion->anioPublicacion  = (int)cJSON_GetNumberValue(anioPublicacion);
        produccion->genero = strdup(cJSON_GetStringValue(genero));
        produccion->resumen = resumen ? strdup(cJSON_GetStringValue(resumen)) : NULL;
        produccion->cantidadEjemplares = cant_ejemplares;

        produccion->ejemplares = malloc(cant_ejemplares * sizeof(Ejemplar));

        for(int j = 0; j < cant_ejemplares; j++) {
            Ejemplar *ejemplar = iniciar_ejemplar();
            cJSON *json_ejemplar = cJSON_GetArrayItem(ejemplares, j);
            cJSON *identificador = cJSON_GetObjectItem(json_ejemplar, "identificador");
            cJSON *disponible = cJSON_GetObjectItem(json_ejemplar, "disponible");
            ejemplar->identificador = strdup(cJSON_GetStringValue(identificador));
            ejemplar->disponible = (int)cJSON_GetNumberValue(disponible);
            produccion->ejemplares[j] = *ejemplar;
            free(ejemplar);
        }
        
        crear_catalogo(catalogo, produccion);
        free(produccion);     
    }
    cJSON_Delete(json);
}

void registrar_producciones(Catalogo *catalogo) {
    FILE *archivo;
    if (archivo = fopen("../data/catalogo.json", "r")) {
        fseek(archivo, 0, SEEK_END);
        long largo = ftell(archivo);
        rewind(archivo);
        char *info = malloc(largo + 1);
        size_t parseado = fread(info, 1, largo, archivo);
        info[parseado] = '\0'; 
        fclose(archivo);
        json_catalogo(catalogo, info);
        free(info);
        
    }

    archivo = fopen("../data/catalogo.json", "w");
    if (archivo == NULL) return;
    cJSON *arr_producciones = cJSON_CreateArray();

    for(int i = 0; i < catalogo->cantidad_producciones; i++) {
        Produccion *p = &catalogo->producciones[i];
        cJSON *obj_produccion = cJSON_CreateObject();
        cJSON *arr_ejemplares = cJSON_CreateArray();
        cJSON_AddStringToObject(obj_produccion, "nombre", p->nombre);
        cJSON_AddStringToObject(obj_produccion, "autor", p->autor);
        cJSON_AddNumberToObject(obj_produccion, "anioPublicacion", p->anioPublicacion); 
        cJSON_AddStringToObject(obj_produccion, "genero", p->genero);
        cJSON_AddStringToObject(obj_produccion, "resumen", p->resumen ? p->resumen : "");
        cJSON_AddNumberToObject(obj_produccion, "cantidadEjemplares", p->cantidadEjemplares);

        for(int j = 0; j < p->cantidadEjemplares; j++) {
            cJSON *obj_ejemplar = cJSON_CreateObject();
            cJSON_AddStringToObject(obj_ejemplar, "identificador", p->ejemplares[j].identificador);
            cJSON_AddNumberToObject(obj_ejemplar, "disponible", p->ejemplares[j].disponible);
            cJSON_AddItemToArray(arr_ejemplares, obj_ejemplar);
        }
        cJSON_AddItemToObject(obj_produccion, "ejemplares", arr_ejemplares);
        cJSON_AddItemToArray(arr_producciones, obj_produccion);
    }

    char *json_string = cJSON_Print(arr_producciones);
    fprintf(archivo, "%s", json_string);
    free(json_string);
    cJSON_Delete(arr_producciones);
    fclose(archivo);
}

int main() {
    char *ruta = "../data/catalogo.txt";
    Catalogo *catalogo = iniciar_catalogo();

    if (validar_datos(ruta) == 0) {
        printf("Procesando..\n");
        FILE *archivo = fopen(ruta, "r"); 
        Produccion *lib1 = crear_produccion(archivo);
        Produccion *lib2 = crear_produccion(archivo);
        Produccion *lib3 = crear_produccion(archivo);

        crear_catalogo(catalogo, lib1);
        crear_catalogo(catalogo, lib2);
        crear_catalogo(catalogo, lib3);

        mostrar_ejemplares(&catalogo->producciones[0]);
        mostrar_ejemplares(&catalogo->producciones[1]);
        mostrar_ejemplares(&catalogo->producciones[2]);

        free(lib1);
        free(lib2);
        free(lib3);

        registrar_producciones(catalogo); // NUEVO: acá faltaba la llamada

        liberar_catalogo(catalogo);
        fclose(archivo);
    } else {
        printf("Datos inválidos\n");
        free(catalogo->producciones);
        free(catalogo);
    }
    return 0;
}