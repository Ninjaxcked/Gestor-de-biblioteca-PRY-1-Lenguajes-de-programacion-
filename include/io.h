#ifndef IO_H
#define IO_H

/**
 * @brief Devuelve el siguiente campo delimitado por '#' dentro de una
 * cadena, avanzando el cursor y modificando la cadena original
 * (inserta '\0' donde estaba el separador). Util para parsear lineas
 * de archivos de lote.
 * @param cursor Puntero al cursor de lectura; se actualiza internamente.
 * @return Puntero al campo leido, o NULL si no quedan mas campos.
*/
char *siguiente_campo(char **cursor);

/**
 * @brief Lee un archivo completo y lo devuelve como una cadena reservada
 * dinamicamente (el llamador debe liberarla con free()). Util para
 * pasarle el contenido a cJSON_Parse().
 * @param ruta Ruta del archivo a leer.
 * @return Cadena con el contenido completo, o NULL si no se pudo leer.
*/
char *leer_archivo_completo(const char *ruta);

/**
 * @brief Escribe una cadena de texto completa en un archivo, sobrescribiendo
 * su contenido previo. Util para guardar el resultado de cJSON_Print().
 * @param ruta Ruta del archivo de destino.
 * @param contenido Cadena a escribir.
 * @return 1 si se escribio correctamente, 0 en caso de error.
*/
int escribir_archivo(const char *ruta, const char *contenido);

#endif