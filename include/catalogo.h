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

/**
 * @brief Crea un catalogo vacio, reservando memoria.
 * @return Puntero al catalogo creado.
*/
Catalogo *iniciar_catalogo(void);

/**
 * @brief Incluye en lote las producciones descritas en un archivo de texto,
 * con el formato nombre#autor#anio#genero#resumen#cantidad por linea.
 * Solo se agregan registros validos y con nombre unico (no repetido en
 * el catalogo). Al finalizar, imprime un reporte de las lineas no
 * procesadas (invalidas o duplicadas).
 * @param cat Catalogo donde se incluyen las producciones.
 * @param rutaArchivo Ruta del archivo con los registros a incluir.
*/
void incluir_lote(Catalogo *cat, const char *rutaArchivo);

/**
 * @brief Libera toda la memoria asociada al catalogo (producciones,
 * ejemplares y el catalogo mismo).
 * @param cat Catalogo a liberar.
*/
void liberar_catalogo(Catalogo *cat);

/**
 * @brief Guarda el catalogo completo (producciones y ejemplares) en un
 * archivo tipo json, para persistencia entre ejecuciones.
 * @param cat Catalogo a guardar.
 * @param ruta Ruta del archivo json de destino.
*/
void catalogo_guardar_json(const Catalogo *cat, const char *ruta);

/**
 * @brief Carga en el catalogo las producciones y ejemplares guardados
 * previamente en un archivo json. Se llama normalmente al iniciar el
 * programa, justo despues de iniciar_catalogo().
 * @param cat Catalogo (vacio) donde se cargan los datos.
 * @param ruta Ruta del archivo json de origen.
*/
void catalogo_cargar_json(Catalogo *cat, const char *ruta);

#endif