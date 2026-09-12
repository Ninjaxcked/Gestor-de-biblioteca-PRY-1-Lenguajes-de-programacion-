#ifndef IO_H
#define IO_H

/**
 * @brief Devuelve el siguiente campo delimitado por '#' dentro de una
 * cadena, avanzando el cursor y modificando la cadena original
 * (inserta '\0' donde estaba el separador). Util para parsear lineas
 * de archivos de lote.
*/
char *siguiente_campo(char **cursor);

/**
 * @brief Lee un archivo completo y lo devuelve como una cadena reservada
 * dinamicamente (el llamador debe liberarla con free()).
*/
char *leer_archivo_completo(const char *ruta);

/**
 * @brief Escribe una cadena de texto completa en un archivo, sobrescribiendo
 * su contenido previo.
 * @return 1 si se escribio correctamente, 0 en caso de error.
*/
int escribir_archivo(const char *ruta, const char *contenido);

/**
 * @brief Convierte una fecha "YYYY-MM-DD" a un numero de dias absolutos
 * (dias desde el 1970-01-01), para poder restar y comparar fechas.
*/
long fecha_a_dias(const char *fecha);

/**
 * @brief Diferencia en dias entre dos fechas (fechaFin - fechaInicio).
 * Positiva si fechaFin es posterior a fechaInicio.
*/
long diferencia_dias(const char *fechaInicio, const char *fechaFin);

/**
 * @brief Indica si dos rangos de fechas [inicio1, fin1] y [inicio2, fin2]
 * se cruzan (comparten al menos un dia).
*/
int rangos_se_cruzan(const char *inicio1, const char *fin1,
                      const char *inicio2, const char *fin2);

#endif