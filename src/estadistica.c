#include "estadistica.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *clave;
    int cantidad;
    float monto;
} Conteo;

static Conteo *buscar_o_crear(Conteo **conteos, int *cantidad, int *capacidad, const char *clave) {
    Conteo *fin = *conteos + *cantidad;
    for (Conteo *c = *conteos; c < fin; c++) {
        if (strcmp(c->clave, clave) == 0) {
            return c;
        }
    }

    if (*cantidad == *capacidad) {
        *capacidad = (*capacidad == 0) ? 4 : (*capacidad * 2);
        *conteos = realloc(*conteos, (*capacidad) * sizeof(Conteo));
    }

    Conteo *nuevo = &(*conteos)[*cantidad];
    nuevo->clave = malloc(strlen(clave) + 1);
    strcpy(nuevo->clave, clave);
    nuevo->cantidad = 0;
    nuevo->monto = 0.0f;
    (*cantidad)++;

    return nuevo;
}

static void imprimir_top(Conteo *conteos, int cantidad, int top, const char *etiquetaCantidad,
                          int mostrarMonto, int ordenarPorMonto) {
    int limite = (cantidad < top) ? cantidad : top;

    for (int puesto = 0; puesto < limite; puesto++) {
        Conteo *mejor = NULL;
        Conteo *fin = conteos + cantidad;

        for (Conteo *c = conteos; c < fin; c++) {
            if (c->cantidad < 0) continue;
            float valorActual = ordenarPorMonto ? c->monto : (float) c->cantidad;
            float valorMejor = (mejor == NULL) ? 0 : (ordenarPorMonto ? mejor->monto : (float) mejor->cantidad);
            if (mejor == NULL || valorActual > valorMejor) {
                mejor = c;
            }
        }

        if (mejor == NULL) break;

        if (mostrarMonto) {
            printf("%d. %s | %s: %d | Monto recaudado: %.2f\n",
                   puesto + 1, mejor->clave, etiquetaCantidad, mejor->cantidad, mejor->monto);
        } else {
            printf("%d. %s | %s: %d\n", puesto + 1, mejor->clave, etiquetaCantidad, mejor->cantidad);
        }

        mejor->cantidad = -1;
    }
}

static void liberar_conteos(Conteo *conteos, int cantidad) {
    Conteo *fin = conteos + cantidad;
    for (Conteo *c = conteos; c < fin; c++) {
        free(c->clave);
    }
    free(conteos);
}

void estadistica_top_producciones(const Prestamos *pre, const Catalogo *cat) {
    Conteo *conteos = NULL;
    int cantidad = 0, capacidad = 0;

    const Prestamo *lista = prestamos_arreglo(pre);
    const Prestamo *fin = lista + prestamos_cantidad(pre);

    for (const Prestamo *p = lista; p < fin; p++) {
        char **finIds = p->idsEjemplares + p->cantidadEjemplares;
        for (char **id = p->idsEjemplares; id < finIds; id++) {
            const char *nombreProduccion = catalogo_nombre_de_ejemplar(cat, *id);
            if (nombreProduccion == NULL) continue;

            Conteo *c = buscar_o_crear(&conteos, &cantidad, &capacidad, nombreProduccion);
            c->cantidad++;
        }
    }

    printf("\n--- Top 3 producciones mas prestadas ---\n");
    imprimir_top(conteos, cantidad, TOP_PRODUCCIONES, "Prestamos", 0, 0);
    liberar_conteos(conteos, cantidad);
}

void estadistica_top_usuarios(const Prestamos *pre) {
    Conteo *conteos = NULL;
    int cantidad = 0, capacidad = 0;

    const Prestamo *lista = prestamos_arreglo(pre);
    const Prestamo *fin = lista + prestamos_cantidad(pre);

    for (const Prestamo *p = lista; p < fin; p++) {
        char claveUsuario[16];
        snprintf(claveUsuario, sizeof(claveUsuario), "%d", p->idUsuario);

        Conteo *c = buscar_o_crear(&conteos, &cantidad, &capacidad, claveUsuario);
        c->cantidad++;
    }

    printf("\n--- Top 3 usuarios con mas prestamos ---\n");
    imprimir_top(conteos, cantidad, TOP_USUARIOS, "Prestamos", 0, 0);
    liberar_conteos(conteos, cantidad);
}

void estadistica_top_meses_recaudado(const Prestamos *pre) {
    Conteo *conteos = NULL;
    int cantidad = 0, capacidad = 0;

    const Prestamo *lista = prestamos_arreglo(pre);
    const Prestamo *fin = lista + prestamos_cantidad(pre);

    for (const Prestamo *p = lista; p < fin; p++) {
        if (p->estado != PRESTAMO_FINALIZADO) continue;

        char mesAnio[8];
        strncpy(mesAnio, p->fechaInicio, 7);
        mesAnio[7] = '\0';

        Conteo *c = buscar_o_crear(&conteos, &cantidad, &capacidad, mesAnio);
        c->cantidad++;
        c->monto += p->monto;
    }

    printf("\n--- Top 5 mes-anio con mayor monto recaudado ---\n");
    imprimir_top(conteos, cantidad, TOP_MESES, "Prestamos", 1, 1);
    liberar_conteos(conteos, cantidad);
}