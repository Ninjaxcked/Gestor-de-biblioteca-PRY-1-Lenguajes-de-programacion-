#ifndef CATALOGO_H
#define CATALOGO_H
#include <stddef.h>

/**
 * @struct Ejemplar
 * @brief Representa un ejemplar fisico de una produccion bibliografica.
*/
typedef struct {
    char *identificador;
    int disponible; /* 1 = disponible, 0 = prestado */
} Ejemplar;

/**
 * @struct Produccion
 * @brief Representa una produccion bibliografica (libro, disco, etc.)
 * junto con sus ejemplares fisicos.
*/
typedef struct {
    char *nombre;
    char *autor;
    int anioPublicacion;
    char *genero;
    char *resumen;
    Ejemplar *ejemplares;
    size_t cantidadEjemplares;
} Produccion;

/**
 * @struct Catalogo
 * @brief Coleccion de producciones bibliograficas. Tipo opaco: main.c
 * no ve sus campos internos, solo catalogo.c conoce la definicion real.
*/
typedef struct Catalogo Catalogo;

Catalogo *iniciar_catalogo(void);

/**
 * @brief Incluye en lote las producciones descritas en un archivo de texto,
 * con el formato nombre#autor#anio#genero#resumen#cantidad por linea.
 * Solo se agregan registros validos y con nombre unico (no repetido en
 * el catalogo). Al finalizar, imprime un reporte de las lineas no
 * procesadas (invalidas o duplicadas).
*/
void incluir_lote(Catalogo *cat, const char *rutaArchivo);

void liberar_catalogo(Catalogo *cat);

void catalogo_guardar_json(const Catalogo *cat, const char *ruta);
void catalogo_cargar_json(Catalogo *cat, const char *ruta);

/**
 * @brief Verifica si existe un ejemplar con el identificador indicado.
*/
int catalogo_existe_ejemplar(const Catalogo *cat, const char *idEjemplar);

/**
 * @brief Devuelve el nombre de la produccion a la que pertenece un
 * ejemplar dado, o NULL si no existe.
*/
const char *catalogo_nombre_de_ejemplar(const Catalogo *cat, const char *idEjemplar);

void catalogo_marcar_prestado(Catalogo *cat, const char *idEjemplar);
void catalogo_marcar_disponible(Catalogo *cat, const char *idEjemplar);

/**
 * @brief Busqueda simple: busca un texto en nombre, autor o resumen
 * (tecnica "contiene", unidos con "o"). Por cada ejemplar de una
 * produccion que haga match, imprime identificador, nombre, resumen
 * y estado (disponible o no).
*/
void catalogo_buscar_simple(const Catalogo *cat, const char *texto);

/**
 * @struct CriterioBusqueda
 * @brief Parametros de la busqueda avanzada. Un campo con texto NULL
 * o vacio ("") se excluye de la busqueda.
*/
typedef struct {
    const char *textoNombre;
    int nombreExacta;   /* 1 = exacta, 0 = contiene */
    const char *textoAutor;
    int autorExacta;
    const char *textoGenero;
    int generoExacta;
    const char *textoResumen;
    int resumenExacta;
    int operadorY;      /* 1 = "y" (deben cumplirse todos los indicados), 0 = "o" */
} CriterioBusqueda;

/**
 * @brief Busqueda avanzada por nombre/autor/genero/resumen, cada uno
 * con tecnica contiene/exacta, combinados con el operador "o"/"y".
 * Por cada ejemplar que haga match, imprime identificador, nombre y resumen.
*/
void catalogo_buscar_avanzada(const Catalogo *cat, const CriterioBusqueda *criterio);

#endif