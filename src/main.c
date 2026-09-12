#include "usuarios.h"
#include "catalogo.h"
#include "prestamos.h"
#include "estadistica.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RUTA_CATALOGO "../data/catalogo.json"
#define RUTA_USUARIOS "../data/usuarios.json"
#define RUTA_PRESTAMOS "../data/prestamos.json"

/* Referencias globales solo para poder guardar y liberar todo de forma
 * centralizada, incluso si la entrada termina inesperadamente (EOF). */
static Usuarios *g_usuarios = NULL;
static Catalogo *g_catalogo = NULL;
static Prestamos *g_prestamos = NULL;

static void guardar_y_salir(int codigo) {
    if (g_usuarios != NULL) {
        usuarios_guardar_json(g_usuarios, RUTA_USUARIOS);
        catalogo_guardar_json(g_catalogo, RUTA_CATALOGO);
        prestamos_guardar_json(g_prestamos, RUTA_PRESTAMOS);

        liberar_prestamos(g_prestamos);
        liberar_catalogo(g_catalogo);
        liberar_usuarios(g_usuarios);
    }
    exit(codigo);
}

static void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Lee una linea de texto, permite que quede vacia (para campos
 * opcionales de la busqueda avanzada). Quita el salto de linea final. */
static void leer_linea_opcional(char *destino, size_t tamano) {
    if (fgets(destino, (int) tamano, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    } else {
        destino[0] = '\0';
    }
}

static int leer_opcion(void) {
    int opcion;
    if (scanf("%d", &opcion) != 1) {
        if (feof(stdin)) {
            printf("\nEntrada finalizada inesperadamente. Guardando y cerrando el programa.\n");
            guardar_y_salir(0);
        }
        limpiar_buffer();
        return -1;
    }
    limpiar_buffer();
    return opcion;
}

/* ---------- Gestion de catalogo ---------- */

static void menu_catalogo(Catalogo *cat) {
    int opcion;
    char ruta[256];

    do {
        printf("\n>> Gestion de catalogo\n");
        printf("1. Incluir en lote\n");
        printf("2. Volver\n");
        printf("Seleccione una opcion: ");
        opcion = leer_opcion();

        if (opcion == 1) {
            printf("Ruta del archivo de lote: ");
            leer_linea_opcional(ruta, sizeof(ruta));
            incluir_lote(cat, ruta);
        }
    } while (opcion != 2);
}

/* ---------- Gestion de usuarios ---------- */

static void menu_usuarios(Usuarios *usr) {
    int opcion;
    char nombre[100], direccion[100];

    do {
        printf("\n>> Gestion de usuarios\n");
        printf("1. Crear usuario\n");
        printf("2. Ver usuarios\n");
        printf("3. Volver\n");
        printf("Seleccione una opcion: ");
        opcion = leer_opcion();

        if (opcion == 1) {
            printf("Identificador (numero): ");
            int identificador = leer_opcion();
            printf("Nombre: ");
            leer_linea_opcional(nombre, sizeof(nombre));
            printf("Direccion: ");
            leer_linea_opcional(direccion, sizeof(direccion));
            if (crear_usuario(usr, identificador, nombre, direccion)) {
                printf("Usuario agregado.\n");
            } else {
                printf("Error: ya existe un usuario con el identificador %d.\n", identificador);
            }
        } else if (opcion == 2) {
            mostrar_usuarios(usr);
        }
    } while (opcion != 3);
}

/* ---------- Estadisticas ---------- */

static void menu_estadisticas(const Prestamos *pre, const Catalogo *cat) {
    char opcion;

    do {
        printf("\n>> Estadisticas\n");
        printf("A. Top 3 producciones mas prestadas\n");
        printf("B. Top 3 usuarios con mas prestamos\n");
        printf("C. Top 5 mes-anio con mas recaudado\n");
        printf("D. Volver\n");
        printf("Seleccione una opcion: ");
        if (scanf(" %c", &opcion) != 1) {
            if (feof(stdin)) { printf("\nEntrada finalizada.\n"); guardar_y_salir(0); }
            opcion = 0;
        }
        limpiar_buffer();

        switch (opcion) {
            case 'A': case 'a': estadistica_top_producciones(pre, cat); break;
            case 'B': case 'b': estadistica_top_usuarios(pre); break;
            case 'C': case 'c': estadistica_top_meses_recaudado(pre); break;
        }
    } while (opcion != 'D' && opcion != 'd');
}

/* ---------- Opciones operativas ---------- */

static void menu_operativo(Catalogo *cat, Usuarios *usr, Prestamos *pre) {
    int opcion;
    char fechaInicio[16], fechaFin[16];

    do {
        printf("\n=== Opciones Operativas ===\n");
        printf("1. Gestion de catalogo\n");
        printf("2. Gestion de usuarios\n");
        printf("3. Historial de prestamos\n");
        printf("4. Vencimiento de prestamos\n");
        printf("5. Estadisticas\n");
        printf("6. Volver\n");
        printf("Seleccione una opcion: ");
        opcion = leer_opcion();

        switch (opcion) {
            case 1: menu_catalogo(cat); break;
            case 2: menu_usuarios(usr); break;
            case 3:
                printf("Fecha inicio (YYYY-MM-DD): ");
                leer_linea_opcional(fechaInicio, sizeof(fechaInicio));
                printf("Fecha fin (YYYY-MM-DD): ");
                leer_linea_opcional(fechaFin, sizeof(fechaFin));
                prestamos_mostrar_historial(pre, fechaInicio, fechaFin);
                break;
            case 4:
                prestamos_mostrar_vencimiento(pre);
                break;
            case 5:
                menu_estadisticas(pre, cat);
                break;
        }
    } while (opcion != 6);
}

/* ---------- Opciones generales ---------- */

static void pedir_criterio_campo(const char *nombreCampo, const char **texto, int *exacta) {
    char *buffer = malloc(200);
    printf("Buscar por %s (vacio = no buscar): ", nombreCampo);
    leer_linea_opcional(buffer, 200);

    if (buffer[0] == '\0') {
        free(buffer);
        *texto = NULL;
        *exacta = 0;
        return;
    }

    *texto = buffer;
    char tecnica[20];
    printf("Tecnica para %s (contiene/exacta): ", nombreCampo);
    leer_linea_opcional(tecnica, sizeof(tecnica));
    *exacta = (strcmp(tecnica, "exacta") == 0);
}

static void menu_busqueda_avanzada(const Catalogo *cat) {
    CriterioBusqueda criterio;
    memset(&criterio, 0, sizeof(criterio));

    pedir_criterio_campo("nombre", &criterio.textoNombre, &criterio.nombreExacta);
    pedir_criterio_campo("autor", &criterio.textoAutor, &criterio.autorExacta);
    pedir_criterio_campo("genero", &criterio.textoGenero, &criterio.generoExacta);
    pedir_criterio_campo("resumen", &criterio.textoResumen, &criterio.resumenExacta);

    char operador[10];
    printf("Operador entre los campos indicados (o/y): ");
    leer_linea_opcional(operador, sizeof(operador));
    criterio.operadorY = (strcmp(operador, "y") == 0);

    catalogo_buscar_avanzada(cat, &criterio);

    free((void *) criterio.textoNombre);
    free((void *) criterio.textoAutor);
    free((void *) criterio.textoGenero);
    free((void *) criterio.textoResumen);
}

static void menu_prestamo(Prestamos *pre, Usuarios *usr, Catalogo *cat) {
    int idUsuario;
    char fechaInicio[16], fechaEntrega[16];

    printf("Identificador de usuario: ");
    idUsuario = leer_opcion();
    printf("Fecha inicio (YYYY-MM-DD): ");
    leer_linea_opcional(fechaInicio, sizeof(fechaInicio));
    printf("Fecha entrega (YYYY-MM-DD): ");
    leer_linea_opcional(fechaEntrega, sizeof(fechaEntrega));

    int capacidad = 4, cantidad = 0;
    char **ejemplares = malloc(capacidad * sizeof(char *));

    printf("Ingrese identificadores de ejemplar (linea vacia para terminar):\n");
    while (1) {
        char buffer[50];
        printf("  Ejemplar: ");
        leer_linea_opcional(buffer, sizeof(buffer));
        if (buffer[0] == '\0') break;

        if (cantidad == capacidad) {
            capacidad *= 2;
            ejemplares = realloc(ejemplares, capacidad * sizeof(char *));
        }
        ejemplares[cantidad] = malloc(strlen(buffer) + 1);
        strcpy(ejemplares[cantidad], buffer);
        cantidad++;
    }

    if (cantidad > 0) {
        prestamos_registrar(pre, usr, cat, idUsuario, fechaInicio, fechaEntrega, ejemplares, cantidad);
    } else {
        printf("No se indico ningun ejemplar.\n");
    }

    for (int i = 0; i < cantidad; i++) free(ejemplares[i]);
    free(ejemplares);
}

static void menu_general(Catalogo *cat, Usuarios *usr, Prestamos *pre) {
    int opcion;
    char texto[200];
    int idPrestamo;
    char fechaDevolucion[16];

    do {
        printf("\n=== Opciones Generales ===\n");
        printf("1. Busqueda simple\n");
        printf("2. Busqueda avanzada\n");
        printf("3. Prestamo de ejemplares\n");
        printf("4. Devolucion de ejemplares\n");
        printf("5. Volver\n");
        printf("Seleccione una opcion: ");
        opcion = leer_opcion();

        switch (opcion) {
            case 1:
                printf("Texto a buscar: ");
                leer_linea_opcional(texto, sizeof(texto));
                catalogo_buscar_simple(cat, texto);
                break;
            case 2:
                menu_busqueda_avanzada(cat);
                break;
            case 3:
                menu_prestamo(pre, usr, cat);
                break;
            case 4:
                printf("Identificador de prestamo: ");
                idPrestamo = leer_opcion();
                printf("Fecha de devolucion (YYYY-MM-DD): ");
                leer_linea_opcional(fechaDevolucion, sizeof(fechaDevolucion));
                prestamos_devolver(pre, cat, idPrestamo, fechaDevolucion);
                break;
        }
    } while (opcion != 5);
}

/* ---------- Main ---------- */

int main(void) {
    g_usuarios = iniciar_usuarios();
    usuarios_cargar_json(g_usuarios, RUTA_USUARIOS);

    g_catalogo = iniciar_catalogo();
    catalogo_cargar_json(g_catalogo, RUTA_CATALOGO);

    g_prestamos = iniciar_prestamos();
    prestamos_cargar_json(g_prestamos, RUTA_PRESTAMOS);

    int opcion;
    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Opciones Operativas\n");
        printf("2. Opciones Generales\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        opcion = leer_opcion();

        switch (opcion) {
            case 1: menu_operativo(g_catalogo, g_usuarios, g_prestamos); break;
            case 2: menu_general(g_catalogo, g_usuarios, g_prestamos); break;
            case 3: printf("Guardando datos...\n"); break;
        }
    } while (opcion != 3);

    guardar_y_salir(0);
    return 0;
}