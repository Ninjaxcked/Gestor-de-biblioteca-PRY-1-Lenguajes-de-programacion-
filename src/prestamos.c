#include "prestamos.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Prestamos {
    Prestamo *lista;
    size_t cantidad;
    size_t capacidad;
    int siguienteId;
};

static char *copiar_texto(const char *origen) {
    char *copia = malloc(strlen(origen) + 1);
    strcpy(copia, origen);
    return copia;
}

Prestamos *iniciar_prestamos(void) {
    Prestamos *pre = malloc(sizeof(Prestamos));
    if (pre == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }

    pre->capacidad = 4;
    pre->cantidad = 0;
    pre->siguienteId = 1;
    pre->lista = malloc(pre->capacidad * sizeof(Prestamo));
    if (pre->lista == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }

    return pre;
}

/* Revisa si un ejemplar ya tiene un prestamo (de cualquier estado) que
 * se cruce con el rango de fechas solicitado. Recorre con puntero. */
static int ejemplar_ocupado_en_rango(const Prestamos *pre, const char *idEjemplar,
                                      const char *fechaInicio, const char *fechaEntrega) {
    Prestamo *fin = pre->lista + pre->cantidad;

    for (Prestamo *p = pre->lista; p < fin; p++) {
        char **finIds = p->idsEjemplares + p->cantidadEjemplares;
        for (char **id = p->idsEjemplares; id < finIds; id++) {
            if (strcmp(*id, idEjemplar) == 0) {
                if (rangos_se_cruzan(fechaInicio, fechaEntrega, p->fechaInicio, p->fechaEntrega)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void prestamos_registrar(Prestamos *pre, Usuarios *usr, Catalogo *cat,
                          int idUsuario, const char *fechaInicio, const char *fechaEntrega,
                          char **idsEjemplares, int cantidadEjemplares) {
    if (!usuarios_existe(usr, idUsuario)) {
        printf("Error: no existe un usuario con identificador %d\n", idUsuario);
        return;
    }

    /* Filtramos solo los ejemplares que existen y estan disponibles
     * para el rango de fechas solicitado */
    char **disponibles = malloc(cantidadEjemplares * sizeof(char *));
    int cantidadDisponibles = 0;

    for (int i = 0; i < cantidadEjemplares; i++) {
        const char *id = idsEjemplares[i];

        if (!catalogo_existe_ejemplar(cat, id)) {
            printf("Aviso: el ejemplar %s no existe, se omite.\n", id);
            continue;
        }
        if (ejemplar_ocupado_en_rango(pre, id, fechaInicio, fechaEntrega)) {
            printf("Aviso: el ejemplar %s no esta disponible en esas fechas, se omite.\n", id);
            continue;
        }

        disponibles[cantidadDisponibles] = copiar_texto(id);
        cantidadDisponibles++;
    }

    if (cantidadDisponibles == 0) {
        printf("No se pudo generar el prestamo: ningun ejemplar disponible.\n");
        free(disponibles);
        return;
    }

    if (pre->cantidad == pre->capacidad) {
        pre->capacidad *= 2;
        pre->lista = realloc(pre->lista, pre->capacidad * sizeof(Prestamo));
        if (pre->lista == NULL) { fprintf(stderr, "Error: no se pudo reservar memoria.\n"); exit(EXIT_FAILURE); }
    }

    Prestamo *nuevo = &pre->lista[pre->cantidad];
    nuevo->identificador = pre->siguienteId++;
    nuevo->idUsuario = idUsuario;
    nuevo->fechaInicio = copiar_texto(fechaInicio);
    nuevo->fechaEntrega = copiar_texto(fechaEntrega);
    nuevo->fechaDevolucion = NULL;
    nuevo->estado = PRESTAMO_ACTIVO;
    nuevo->idsEjemplares = disponibles;
    nuevo->cantidadEjemplares = cantidadDisponibles;
    nuevo->entregaTardia = 0;
    nuevo->monto = 0.0f;

    pre->cantidad++;

    /* Marcamos los ejemplares como prestados (estado rapido para busqueda) */
    for (int i = 0; i < cantidadDisponibles; i++) {
        catalogo_marcar_prestado(cat, disponibles[i]);
    }

    /* Comprobante */
    printf("\n--- Comprobante de prestamo ---\n");
    printf("Prestamo: %d | Usuario: %s\n", nuevo->identificador, usuarios_nombre(usr, idUsuario));
    printf("Fecha inicio: %s | Fecha entrega: %s\n", nuevo->fechaInicio, nuevo->fechaEntrega);
    for (int i = 0; i < cantidadDisponibles; i++) {
        printf("  - %s (%s)\n", disponibles[i], catalogo_nombre_de_ejemplar(cat, disponibles[i]));
    }
}

static const char *texto_estado(EstadoPrestamo estado) {
    switch (estado) {
        case PRESTAMO_ACTIVO: return "activo";
        case PRESTAMO_VENCIDO: return "vencido";
        case PRESTAMO_FINALIZADO: return "finalizado";
    }
    return "desconocido";
}

void prestamos_mostrar_historial(const Prestamos *pre, const char *fechaInicio, const char *fechaFin) {
    Prestamo *fin = pre->lista + pre->cantidad;
    int mostrados = 0;

    for (Prestamo *p = pre->lista; p < fin; p++) {
        long i1 = fecha_a_dias(fechaInicio);
        long f1 = fecha_a_dias(fechaFin);
        long fEntrega = fecha_a_dias(p->fechaEntrega);

        if (fEntrega < i1 || fEntrega > f1) continue;

        printf("Prestamo %d | Usuario id: %d | Estado: %s\n",
               p->identificador, p->idUsuario, texto_estado(p->estado));

        char **finIds = p->idsEjemplares + p->cantidadEjemplares;
        for (char **id = p->idsEjemplares; id < finIds; id++) {
            printf("  - Ejemplar: %s\n", *id);
        }

        if (p->estado == PRESTAMO_FINALIZADO) {
            printf("  Entrega tardia: %s\n", p->entregaTardia ? "si" : "no");
        }

        mostrados++;
    }

    if (mostrados == 0) {
        printf("No hay prestamos en ese rango de fechas.\n");
    }
}

void prestamos_mostrar_vencimiento(const Prestamos *pre) {
    time_t ahora = time(NULL);
    struct tm *tmAhora = localtime(&ahora);
    char fechaHoy[11];
    strftime(fechaHoy, sizeof(fechaHoy), "%Y-%m-%d", tmAhora);
    long diasHoy = fecha_a_dias(fechaHoy);

    Prestamo *fin = pre->lista + pre->cantidad;
    int mostrados = 0;

    for (Prestamo *p = pre->lista; p < fin; p++) {
        if (p->estado == PRESTAMO_FINALIZADO) continue;

        long diasEntrega = fecha_a_dias(p->fechaEntrega);
        long diferencia = diasEntrega - diasHoy;

        if (diferencia < 0) {
            printf("Prestamo %d | Usuario id: %d | Fecha entrega: %s | VENCIDO\n",
                   p->identificador, p->idUsuario, p->fechaEntrega);
        } else if (diferencia <= 5) {
            printf("Prestamo %d | Usuario id: %d | Fecha entrega: %s | PROXIMO A VENCER\n",
                   p->identificador, p->idUsuario, p->fechaEntrega);
        } else {
            continue;
        }

        char **finIds = p->idsEjemplares + p->cantidadEjemplares;
        for (char **id = p->idsEjemplares; id < finIds; id++) {
            printf("  - Ejemplar: %s\n", *id);
        }
        mostrados++;
    }

    if (mostrados == 0) {
        printf("No hay prestamos vencidos ni proximos a vencer.\n");
    }
}


static float calcular_monto(long duracion, long diasTardios) {
    float tarifaDia, tarifaTardia;

    if (duracion <= 7) { tarifaDia = 175; tarifaTardia = 100; }
    else if (duracion <= 15) { tarifaDia = 150; tarifaTardia = 75; }
    else { tarifaDia = 100; tarifaTardia = 50; }

    float monto = duracion * tarifaDia;
    if (diasTardios > 0) {
        monto += diasTardios * tarifaTardia;
    }
    return monto;
}

void prestamos_devolver(Prestamos *pre, Catalogo *cat, int idPrestamo, const char *fechaDevolucion) {
    Prestamo *fin = pre->lista + pre->cantidad;
    Prestamo *encontrado = NULL;

    for (Prestamo *p = pre->lista; p < fin; p++) {
        if (p->identificador == idPrestamo) { encontrado = p; break; }
    }

    if (encontrado == NULL) {
        printf("Error: no existe un prestamo con identificador %d\n", idPrestamo);
        return;
    }
    if (encontrado->estado == PRESTAMO_FINALIZADO) {
        printf("Error: el prestamo %d ya fue devuelto.\n", idPrestamo);
        return;
    }

    long duracion = diferencia_dias(encontrado->fechaInicio, fechaDevolucion);
    long diasTardios = diferencia_dias(encontrado->fechaEntrega, fechaDevolucion);
    if (diasTardios < 0) diasTardios = 0;

    encontrado->fechaDevolucion = copiar_texto(fechaDevolucion);
    encontrado->estado = PRESTAMO_FINALIZADO;
    encontrado->entregaTardia = (diasTardios > 0) ? 1 : 0;
    encontrado->monto = calcular_monto(duracion, diasTardios);

    char **finIds = encontrado->idsEjemplares + encontrado->cantidadEjemplares;
    for (char **id = encontrado->idsEjemplares; id < finIds; id++) {
        catalogo_marcar_disponible(cat, *id);
    }

    printf("\n--- Comprobante de devolucion ---\n");
    printf("Prestamo: %d | Fecha devolucion: %s\n", encontrado->identificador, fechaDevolucion);
    printf("Entrega tardia: %s\n", encontrado->entregaTardia ? "si" : "no");
    printf("Monto a cancelar: %.2f\n", encontrado->monto);
}

void liberar_prestamos(Prestamos *pre) {
    Prestamo *fin = pre->lista + pre->cantidad;
    for (Prestamo *p = pre->lista; p < fin; p++) {
        free(p->fechaInicio);
        free(p->fechaEntrega);
        free(p->fechaDevolucion);

        char **finIds = p->idsEjemplares + p->cantidadEjemplares;
        for (char **id = p->idsEjemplares; id < finIds; id++) {
            free(*id);
        }
        free(p->idsEjemplares);
    }
    free(pre->lista);
    free(pre);
}

void prestamos_guardar_json(const Prestamos *pre, const char *ruta) {
    (void) pre;
    printf("TODO: prestamos_guardar_json() aun no implementado (ruta: %s)\n", ruta);
}

void prestamos_cargar_json(Prestamos *pre, const char *ruta) {
    (void) pre;
    printf("TODO: prestamos_cargar_json() aun no implementado (ruta: %s)\n", ruta);
}

const Prestamo *prestamos_arreglo(const Prestamos *pre) {
    return pre->lista;
}

size_t prestamos_cantidad(const Prestamos *pre) {
    return pre->cantidad;
}