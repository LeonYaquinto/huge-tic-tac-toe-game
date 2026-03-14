#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char tablero[3][3];
  char ganador;
} subtablero;

typedef struct {
  subtablero subtableros[3][3];
  char ganador;
} tablerogeneral;

void separarnombres(char *p, char *nombrea, char *nombreb);

void guardar_resultado(tablerogeneral *tablero, char *nombreGanador);

void inicio_subtablero(subtablero *tablero);

void inicio_tablero(tablerogeneral *tablero);

void imprr(subtablero tablero, int fila);

void imprimir_filas(tablerogeneral *tablero);

char verificar_subtablero(subtablero *tablero);

char verificar_tablero(tablerogeneral *tablero, char turno);

int subtablero_lleno(subtablero *tablero);

int realizar_jugada(tablerogeneral *tablero, int subtablero_x, int subtablero_y, int x, int y, char jugador);

void jueguito(tablerogeneral *tablero, char *nombreA, char *nombreB);

