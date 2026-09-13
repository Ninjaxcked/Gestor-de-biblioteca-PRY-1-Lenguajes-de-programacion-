#ifndef PRESTAMOS_H
#define PRESTAMOS_H
#include "prestamo.h"
#include "catalogo.h"
#include "usuarios.h"

/**
 * @struct Prestamos
 * @brief Coleccion de prestamos. Tipo opaco: main.c no ve sus campos
 * internos, solo prestamos.c conoce la definicion real.
*/
typedef struct Prestamos Prestamos;

/**
 * @brief Crea una coleccion de prestamos vacia, reservando memoria.
 * @return Puntero a la coleccion creada.
*/
Prestamos *iniciar_prestamos(void);

/**
 * @brief Registra un nuevo prestamo: verifica disponibilidad de cada
 * ejemplar solicitado para las fechas indicadas, genera el comprobante
 * y actualiza el stock de ejemplares en el catalogo.
 * @param pre Coleccion de prestamos donde se registra.
 * @param usr Coleccion de usuarios (para validar el usuario indicado).
 * @param cat Catalogo (para verificar y actualizar disponibilidad).
 * @param idUsuario Identificador del usuario que solicita el prestamo.
 * @param fechaInicio Fecha de inicio del prestamo.
 * @param fechaEntrega Fecha limite de devolucion.
 * @param idsEjemplares Arreglo de identificadores de ejemplares solicitados.
 * @param cantidadEjemplares Cantidad de ejemplares en idsEjemplares.
*/
void prestamos_registrar(Prestamos *pre, Usuarios *usr, Catalogo *cat,
                          int idUsuario, const char *fechaInicio, const char *fechaEntrega,
                          char **idsEjemplares, int cantidadEjemplares);

/**
 * @brief Muestra todos los prestamos generados en un rango de fechas
 * (considerando la fecha de entrega), con su estado, ejemplares y si
 * hubo entrega tardia (para los finalizados).
 * @param pre Coleccion de prestamos.
 * @param fechaInicio Inicio del rango de fechas.
 * @param fechaFin Fin del rango de fechas.
*/
void prestamos_mostrar_historial(const Prestamos *pre, const char *fechaInicio, const char *fechaFin);

/**
 * @brief Muestra los prestamos vencidos y proximos a vencer (0 a 5 dias),
 * segun la fecha de sistema.
 * @param pre Coleccion de prestamos.
*/
void prestamos_mostrar_vencimiento(const Prestamos *pre);

/**
 * @brief Registra la devolucion de un prestamo: calcula el monto segun
 * la tabla de tarifas, actualiza el estado del ejemplar en el catalogo
 * y muestra el comprobante correspondiente.
 * @param pre Coleccion de prestamos.
 * @param cat Catalogo (para actualizar el estado del ejemplar devuelto).
 * @param idPrestamo Identificador del prestamo a devolver.
 * @param fechaDevolucion Fecha en la que se realiza la devolucion.
*/
void prestamos_devolver(Prestamos *pre, Catalogo *cat, int idPrestamo, const char *fechaDevolucion);

/**
 * @brief Libera toda la memoria asociada a la coleccion de prestamos.
 * @param pre Coleccion a liberar.
*/
void liberar_prestamos(Prestamos *pre);

/**
 * @brief Guarda todos los prestamos en un archivo tipo json.
 * @param pre Coleccion de prestamos a guardar.
 * @param ruta Ruta del archivo json de destino.
*/
void prestamos_guardar_json(const Prestamos *pre, const char *ruta);

/**
 * @brief Carga los prestamos guardados previamente desde un archivo json.
 * @param pre Coleccion (vacia) donde se cargan los datos.
 * @param ruta Ruta del archivo json de origen.
*/
void prestamos_cargar_json(Prestamos *pre, const char *ruta);

/**
 * @brief Devuelve un puntero de solo lectura al arreglo interno de
 * prestamos, para que otros modulos (como estadistica) puedan
 * recorrerlo sin acceder a los campos de gestion internos.
*/
const Prestamo *prestamos_arreglo(const Prestamos *pre);

/**
 * @brief Devuelve la cantidad de prestamos almacenados actualmente.
*/
size_t prestamos_cantidad(const Prestamos *pre);

#endif