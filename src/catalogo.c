#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cJSON.h"
#include "config.h"
#include "catalogo.h"

struct Catalogo {
    Produccion *producciones;
    size_t capacidad_inicial;
    size_t cantidad_producciones;
    int siguienteIdEjemplar;
};

/* ---------- Lectura de lineas y parseo ---------- */

static char *leer_linea(FILE *archivo) {
    int buffer = BUFFER_INICIAL;
    char *linea = malloc(buffer);
    int largo = 0;
    int c;

    if (linea == NULL) return NULL;

    while ((c = fgetc(archivo)) != '\n' && c != EOF) {
        if (largo + 1 >= buffer) {
            buffer *= 2;
            char *ptr = realloc(linea, buffer);
            if (ptr == NULL) { free(linea); return NULL; }
            linea = ptr;
        }
        linea[largo++] = c;
    }

    if (largo == 0 && c == EOF) {
        free(linea);
        return NULL;
    }
    linea[largo] = '\0';
    return linea;
}

/* ---------- Produccion / Ejemplar ---------- */

static Produccion *iniciar_produccion(void) {
    Produccion *produccion = malloc(sizeof(Produccion));
    if (produccion == NULL) return NULL;

    produccion->nombre = NULL;
    produccion->autor = NULL;
    produccion->anioPublicacion = 0;
    produccion->genero = NULL;
    produccion->resumen = NULL;
    produccion->ejemplares = NULL;
    produccion->cantidadEjemplares = 0;
    return produccion;
}

static Ejemplar *iniciar_ejemplar(void) {
    Ejemplar *ejemplar = malloc(sizeof(Ejemplar));
    if (ejemplar == NULL) return NULL;
    ejemplar->identificador = NULL;
    ejemplar->disponible = 1;
    return ejemplar;
}

static void crear_ejemplar(Produccion *produccion, size_t indice, int *siguienteId) {
    Ejemplar *ejemplar = iniciar_ejemplar();
    if (ejemplar == NULL) return;

    ejemplar->disponible = 1;
    ejemplar->identificador = malloc(16);
    if (ejemplar->identificador == NULL) { free(ejemplar); return; }

    snprintf(ejemplar->identificador, 16, "LIB-%04d", *siguienteId);
    (*siguienteId)++;

    produccion->ejemplares[indice] = *ejemplar;
    free(ejemplar);
}

static void asignar_ejemplares(Produccion *produccion, int *siguienteId) {
    produccion->ejemplares = malloc(produccion->cantidadEjemplares * sizeof(Ejemplar));
    if (produccion->ejemplares == NULL) return;

    for (size_t i = 0; i < produccion->cantidadEjemplares; i++) {
        crear_ejemplar(produccion, i, siguienteId);
    }
}

static void liberar_resto(Produccion *produccion) {
    if (produccion == NULL) return;

    for (size_t i = 0; i < produccion->cantidadEjemplares; i++) {
        free(produccion->ejemplares[i].identificador);
    }
    free(produccion->ejemplares);
    free(produccion->resumen);
    free(produccion->genero);
    free(produccion->nombre);
    free(produccion->autor);
}

static void liberar_produccion(Produccion *produccion) {
    liberar_resto(produccion);
    free(produccion);
}

/* Parsea una linea del archivo de lote y arma una Produccion.
 * Devuelve NULL cuando ya no hay mas lineas (fin de archivo). Si la
 * linea esta incompleta, devuelve una Produccion con nombre == NULL,
 * que el llamador debe tratar como "no procesado". */
static Produccion *crear_produccion(FILE *archivo, int *siguienteId) {
    char *linea = leer_linea(archivo);
    if (linea == NULL) return NULL;

    Produccion *produccion = iniciar_produccion();
    char *token = strtok(linea, "#");

    if (token != NULL) { produccion->nombre = strdup(token); token = strtok(NULL, "#"); }
    if (token != NULL) { produccion->autor = strdup(token); token = strtok(NULL, "#"); }
    if (token != NULL) { produccion->anioPublicacion = atoi(token); token = strtok(NULL, "#"); }
    if (token != NULL) { produccion->genero = strdup(token); token = strtok(NULL, "#"); }
    if (token != NULL) { produccion->resumen = strdup(token); token = strtok(NULL, "#"); }
    if (token != NULL) { produccion->cantidadEjemplares = atoi(token); }

    free(linea);

    if (produccion->autor == NULL || produccion->genero == NULL ||
        produccion->resumen == NULL || produccion->cantidadEjemplares == 0) {
        /* formato invalido: se devuelve tal cual, el llamador decide */
        return produccion;
    }

    asignar_ejemplares(produccion, siguienteId);
    return produccion;
}

/* ---------- Catalogo ---------- */

Catalogo *iniciar_catalogo(void) {
    Catalogo *catalogo = malloc(sizeof(Catalogo));
    if (catalogo == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }

    catalogo->capacidad_inicial = BUFFER_INICIAL;
    catalogo->cantidad_producciones = 0;
    catalogo->siguienteIdEjemplar = 1;
    catalogo->producciones = malloc(catalogo->capacidad_inicial * sizeof(Produccion));
    if (catalogo->producciones == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }

    return catalogo;
}

void liberar_catalogo(Catalogo *catalogo) {
    if (catalogo == NULL) return;
    for (size_t i = 0; i < catalogo->cantidad_producciones; i++) {
        liberar_resto(&catalogo->producciones[i]);
    }
    free(catalogo->producciones);
    free(catalogo);
}

static int existe_produccion(const Catalogo *catalogo, const char *nombre) {
    Produccion *fin = catalogo->producciones + catalogo->cantidad_producciones;
    for (Produccion *p = catalogo->producciones; p < fin; p++) {
        if (strcmp(p->nombre, nombre) == 0) return 1;
    }
    return 0;
}

/* Agrega una produccion ya validada; crece el arreglo solo cuando
 * realmente esta lleno. */
static void agregar_al_catalogo(Catalogo *catalogo, Produccion *produccion) {
    if (catalogo->cantidad_producciones == catalogo->capacidad_inicial) {
        catalogo->capacidad_inicial *= 2;
        Produccion *temp = realloc(catalogo->producciones, catalogo->capacidad_inicial * sizeof(Produccion));
        if (temp == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }
        catalogo->producciones = temp;
    }
    catalogo->producciones[catalogo->cantidad_producciones] = *produccion;
    catalogo->cantidad_producciones++;
}

void incluir_lote(Catalogo *catalogo, const char *rutaArchivo) {
    FILE *archivo = fopen(rutaArchivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo '%s'\n", rutaArchivo);
        return;
    }

    int noProcesados = 0;
    Produccion *p;

    while ((p = crear_produccion(archivo, &catalogo->siguienteIdEjemplar)) != NULL) {
        if (p->nombre == NULL || p->autor == NULL || p->genero == NULL ||
            p->resumen == NULL || p->cantidadEjemplares == 0) {
            printf("No procesado (formato invalido)\n");
            liberar_produccion(p);
            noProcesados++;
            continue;
        }
        if (existe_produccion(catalogo, p->nombre)) {
            printf("No procesado (nombre duplicado): %s\n", p->nombre);
            liberar_produccion(p);
            noProcesados++;
            continue;
        }

        agregar_al_catalogo(catalogo, p);
        free(p); /* el contenido ya se copio dentro del catalogo */
    }

    printf("Registros no procesados: %d\n", noProcesados);
    fclose(archivo);
}

/* ---------- Busqueda de ejemplar por id (uso interno y externo) ---------- */

static Ejemplar *buscar_ejemplar(const Catalogo *catalogo, const char *idEjemplar, const char **nombreProduccion) {
    Produccion *finP = catalogo->producciones + catalogo->cantidad_producciones;
    for (Produccion *p = catalogo->producciones; p < finP; p++) {
        Ejemplar *finE = p->ejemplares + p->cantidadEjemplares;
        for (Ejemplar *e = p->ejemplares; e < finE; e++) {
            if (strcmp(e->identificador, idEjemplar) == 0) {
                if (nombreProduccion != NULL) *nombreProduccion = p->nombre;
                return e;
            }
        }
    }
    return NULL;
}

int catalogo_existe_ejemplar(const Catalogo *catalogo, const char *idEjemplar) {
    return buscar_ejemplar(catalogo, idEjemplar, NULL) != NULL;
}

const char *catalogo_nombre_de_ejemplar(const Catalogo *catalogo, const char *idEjemplar) {
    const char *nombre = NULL;
    buscar_ejemplar(catalogo, idEjemplar, &nombre);
    return nombre;
}

void catalogo_marcar_prestado(Catalogo *catalogo, const char *idEjemplar) {
    Ejemplar *e = buscar_ejemplar(catalogo, idEjemplar, NULL);
    if (e != NULL) e->disponible = 0;
}

void catalogo_marcar_disponible(Catalogo *catalogo, const char *idEjemplar) {
    Ejemplar *e = buscar_ejemplar(catalogo, idEjemplar, NULL);
    if (e != NULL) e->disponible = 1;
}

/* ---------- Busquedas ---------- */

/* strstr insensible a mayusculas/minusculas no es estandar en C, y el
 * enunciado no pide distinguir mayusculas, asi que se usa strstr tal
 * cual (sensible a mayusculas). */
static int contiene(const char *texto, const char *buscado) {
    return strstr(texto, buscado) != NULL;
}

void catalogo_buscar_simple(const Catalogo *catalogo, const char *texto) {
    Produccion *finP = catalogo->producciones + catalogo->cantidad_producciones;
    int encontrados = 0;

    for (Produccion *p = catalogo->producciones; p < finP; p++) {
        int coincide = contiene(p->nombre, texto) || contiene(p->autor, texto) || contiene(p->resumen, texto);
        if (!coincide) continue;

        Ejemplar *finE = p->ejemplares + p->cantidadEjemplares;
        for (Ejemplar *e = p->ejemplares; e < finE; e++) {
            printf("%s | %s | %s | %s\n", e->identificador, p->nombre, p->resumen,
                   e->disponible ? "disponible" : "no disponible");
            encontrados++;
        }
    }

    if (encontrados == 0) printf("No se encontraron coincidencias.\n");
}

/* Evalua un campo contra su criterio (contiene/exacta). Si el campo de
 * busqueda es NULL o vacio, se considera "no aplica" y devuelve -1
 * (para que el llamador lo excluya del operador o/y). */
static int evaluar_campo(const char *valor, const char *buscado, int exacta) {
    if (buscado == NULL || buscado[0] == '\0') return -1;
    if (exacta) return strcmp(valor, buscado) == 0;
    return contiene(valor, buscado);
}

static int cumple_criterio(const Produccion *p, const CriterioBusqueda *criterio) {
    int resultados[4];
    int cantidad = 0;

    int r;
    r = evaluar_campo(p->nombre, criterio->textoNombre, criterio->nombreExacta);
    if (r != -1) resultados[cantidad++] = r;
    r = evaluar_campo(p->autor, criterio->textoAutor, criterio->autorExacta);
    if (r != -1) resultados[cantidad++] = r;
    r = evaluar_campo(p->genero, criterio->textoGenero, criterio->generoExacta);
    if (r != -1) resultados[cantidad++] = r;
    r = evaluar_campo(p->resumen, criterio->textoResumen, criterio->resumenExacta);
    if (r != -1) resultados[cantidad++] = r;

    if (cantidad == 0) return 0; /* no se indico ningun campo */

    for (int i = 0; i < cantidad; i++) {
        if (criterio->operadorY && !resultados[i]) return 0;   /* "y": todos deben cumplir */
        if (!criterio->operadorY && resultados[i]) return 1;   /* "o": con uno que cumpla alcanza */
    }
    return criterio->operadorY ? 1 : 0;
}

void catalogo_buscar_avanzada(const Catalogo *catalogo, const CriterioBusqueda *criterio) {
    Produccion *finP = catalogo->producciones + catalogo->cantidad_producciones;
    int encontrados = 0;

    for (Produccion *p = catalogo->producciones; p < finP; p++) {
        if (!cumple_criterio(p, criterio)) continue;

        Ejemplar *finE = p->ejemplares + p->cantidadEjemplares;
        for (Ejemplar *e = p->ejemplares; e < finE; e++) {
            printf("%s | %s | %s\n", e->identificador, p->nombre, p->resumen);
            encontrados++;
        }
    }

    if (encontrados == 0) printf("No se encontraron coincidencias.\n");
}

/* ---------- Persistencia JSON ---------- */

void catalogo_guardar_json(const Catalogo *catalogo, const char *ruta) {
    cJSON *arregloProducciones = cJSON_CreateArray();

    Produccion *finP = catalogo->producciones + catalogo->cantidad_producciones;
    for (Produccion *p = catalogo->producciones; p < finP; p++) {
        cJSON *objP = cJSON_CreateObject();
        cJSON_AddStringToObject(objP, "nombre", p->nombre);
        cJSON_AddStringToObject(objP, "autor", p->autor);
        cJSON_AddNumberToObject(objP, "anioPublicacion", p->anioPublicacion);
        cJSON_AddStringToObject(objP, "genero", p->genero);
        cJSON_AddStringToObject(objP, "resumen", p->resumen);
        cJSON_AddNumberToObject(objP, "cantidadEjemplares", (double) p->cantidadEjemplares);

        cJSON *arregloEjemplares = cJSON_CreateArray();
        Ejemplar *finE = p->ejemplares + p->cantidadEjemplares;
        for (Ejemplar *e = p->ejemplares; e < finE; e++) {
            cJSON *objE = cJSON_CreateObject();
            cJSON_AddStringToObject(objE, "identificador", e->identificador);
            cJSON_AddNumberToObject(objE, "disponible", e->disponible);
            cJSON_AddItemToArray(arregloEjemplares, objE);
        }
        cJSON_AddItemToObject(objP, "ejemplares", arregloEjemplares);
        cJSON_AddItemToArray(arregloProducciones, objP);
    }

    FILE *archivo = fopen(ruta, "w");
    if (archivo != NULL) {
        char *texto = cJSON_Print(arregloProducciones);
        fputs(texto, archivo);
        free(texto);
        fclose(archivo);
    }
    cJSON_Delete(arregloProducciones);
}

/* Busca el mayor numero de secuencia usado en los identificadores con
 * formato "LIB-####", para que siguienteIdEjemplar continue desde ahi
 * y no se repitan identificadores tras cargar datos guardados. */
static void actualizar_siguiente_id(Catalogo *catalogo) {
    Produccion *finP = catalogo->producciones + catalogo->cantidad_producciones;
    for (Produccion *p = catalogo->producciones; p < finP; p++) {
        Ejemplar *finE = p->ejemplares + p->cantidadEjemplares;
        for (Ejemplar *e = p->ejemplares; e < finE; e++) {
            int numero = atoi(strrchr(e->identificador, '-') + 1);
            if (numero >= catalogo->siguienteIdEjemplar) {
                catalogo->siguienteIdEjemplar = numero + 1;
            }
        }
    }
}

void catalogo_cargar_json(Catalogo *catalogo, const char *ruta) {
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) return;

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
        cJSON *objP = cJSON_GetArrayItem(arreglo, i);

        Produccion *p = iniciar_produccion();
        p->nombre = strdup(cJSON_GetStringValue(cJSON_GetObjectItem(objP, "nombre")));
        p->autor = strdup(cJSON_GetStringValue(cJSON_GetObjectItem(objP, "autor")));
        p->anioPublicacion = (int) cJSON_GetNumberValue(cJSON_GetObjectItem(objP, "anioPublicacion"));
        p->genero = strdup(cJSON_GetStringValue(cJSON_GetObjectItem(objP, "genero")));
        p->resumen = strdup(cJSON_GetStringValue(cJSON_GetObjectItem(objP, "resumen")));
        p->cantidadEjemplares = (size_t) cJSON_GetNumberValue(cJSON_GetObjectItem(objP, "cantidadEjemplares"));

        cJSON *arregloEjemplares = cJSON_GetObjectItem(objP, "ejemplares");
        p->ejemplares = malloc(p->cantidadEjemplares * sizeof(Ejemplar));
        for (size_t j = 0; j < p->cantidadEjemplares; j++) {
            cJSON *objE = cJSON_GetArrayItem(arregloEjemplares, (int) j);
            p->ejemplares[j].identificador = strdup(cJSON_GetStringValue(cJSON_GetObjectItem(objE, "identificador")));
            p->ejemplares[j].disponible = (int) cJSON_GetNumberValue(cJSON_GetObjectItem(objE, "disponible"));
        }

        agregar_al_catalogo(catalogo, p);
        free(p);
    }

    cJSON_Delete(arreglo);
    actualizar_siguiente_id(catalogo);
}