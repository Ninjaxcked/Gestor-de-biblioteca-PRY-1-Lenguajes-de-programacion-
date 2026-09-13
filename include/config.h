#ifndef CONFIG_H
#define CONFIG_H
#include <stdio.h>
#include <string.h>

#define BUFFER_INICIAL 10

/* --- Tabla de tarifas de prestamo (segun duracion) --- */
#define LIMITE_DIAS_TRAMO1 7    /* 1 a 7 dias */
#define LIMITE_DIAS_TRAMO2 15   /* 8 a 15 dias (mas de TRAMO1 y hasta TRAMO2) */
#define TARIFA_DIA_TRAMO1 175
#define TARIFA_TARDIA_TRAMO1 100
#define TARIFA_DIA_TRAMO2 150
#define TARIFA_TARDIA_TRAMO2 75
#define TARIFA_DIA_TRAMO3 100   /* 16 dias o mas */
#define TARIFA_TARDIA_TRAMO3 50

/* --- Vencimiento de prestamos --- */
#define DIAS_PROXIMO_A_VENCER 5

/* --- Cantidad de resultados en cada estadistica --- */
#define TOP_PRODUCCIONES 3
#define TOP_USUARIOS 3
#define TOP_MESES 5

#endif // CONFIG_H