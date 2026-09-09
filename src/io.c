#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *siguiente_campo(char **cursor) {
    if (*cursor == NULL) {
        return NULL;
    }

    char *inicio = *cursor;
    char *separador = strchr(inicio, '#');

    if (separador != NULL) {
        *separador = '\0';
        *cursor = separador + 1;
    } else {
        *cursor = NULL;
    }

    return inicio;
}

char *leer_archivo_completo(const char *ruta) {
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) {
        return NULL;
    }

    fseek(archivo, 0, SEEK_END);
    long tamano = ftell(archivo);
    rewind(archivo);

    char *contenido = malloc(tamano + 1);
    if (contenido == NULL) {
        fclose(archivo);
        return NULL;
    }

    size_t leidos = fread(contenido, 1, tamano, archivo);
    contenido[leidos] = '\0';

    fclose(archivo);
    return contenido;
}

int escribir_archivo(const char *ruta, const char *contenido) {
    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL) {
        return 0;
    }

    fputs(contenido, archivo);
    fclose(archivo);
    return 1;
}

/* Algoritmo de Howard Hinnant (days_from_civil): convierte una fecha
 * calendario (anio, mes, dia) a dias desde 1970-01-01, sin depender de
 * zonas horarias ni de <time.h>. Valido para el calendario gregoriano. */
static long dias_desde_civil(int anio, int mes, int dia) {
    anio -= mes <= 2;
    long era = (anio >= 0 ? anio : anio - 399) / 400;
    long yoe = anio - era * 400;
    long doy = (153 * (mes + (mes > 2 ? -3 : 9)) + 2) / 5 + dia - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

long fecha_a_dias(const char *fecha) {
    int anio, mes, dia;
    sscanf(fecha, "%d-%d-%d", &anio, &mes, &dia);
    return dias_desde_civil(anio, mes, dia);
}

long diferencia_dias(const char *fechaInicio, const char *fechaFin) {
    return fecha_a_dias(fechaFin) - fecha_a_dias(fechaInicio);
}

int rangos_se_cruzan(const char *inicio1, const char *fin1,
                      const char *inicio2, const char *fin2) {
    long i1 = fecha_a_dias(inicio1);
    long f1 = fecha_a_dias(fin1);
    long i2 = fecha_a_dias(inicio2);
    long f2 = fecha_a_dias(fin2);

    return (i1 <= f2) && (i2 <= f1);
}