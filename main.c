#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tateti.h"

void separarnombres(char *p, char *nombrea, char *nombreb) {
  int i = 0;
  for (; *p != '\n' && *p != '\0'; p++, i++) {
    nombrea[i] = *p;
  }
  nombrea[i] = '\0';
  if (*p == '\n') p++;
  strcpy(nombreb, p);
  printf("Jugador X: %s\n", nombrea);
  printf("Jugador O: %s\n", nombreb);
}

void guardar_resultado(tablerogeneral *tablero, char *nombreGanador) {
  FILE *archivo = fopen("resultado.txt", "w");
  if (archivo == NULL) {
    printf("No se pudo abrir el archivo de salida.\n");
    return;
  }
  if(tablero->ganador== 'E'){
    fprintf(archivo, "El juego terminó en empate.\n");
  } else {
     fprintf(archivo, "Ganador: %s\n\n", nombreGanador);
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      for (int k = 0; k < 3; k++) {
        fprintf(archivo, " %c  %c  %c ", tablero->subtableros[i][k].tablero[j][0], tablero->subtableros[i][k].tablero[j][1], tablero->subtableros[i][k].tablero[j][2]);
        if (k < 2)
          fprintf(archivo, "|");
      }
      fprintf(archivo, "\n");
    }
    if (i < 2)
      fprintf(archivo, " ---------------------------\n");
  }

  fclose(archivo);
}

void inicio_subtablero(subtablero *tablero) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      tablero->tablero[i][j] = ' ';
    }
  }
  tablero->ganador = ' ';
}

void inicio_tablero(tablerogeneral *tablero) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      inicio_subtablero(&tablero->subtableros[i][j]);
    }
  }
  tablero->ganador = ' ';

}

void imprr(subtablero tablero, int fila){
  printf(" %c  %c  %c ", tablero.tablero[fila][0], tablero.tablero[fila][1], tablero.tablero[fila][2]);
}

void imprimir_filas(tablerogeneral *tablero){
  for(int i = 0; i<3; i++){
    for(int j = 0; j < 3; j++){
      for(int k = 0; k < 3; k++){
        imprr(tablero->subtableros[i][k], j);
          if(k<2)
            printf("|");
      }

      printf("\n");
    }
    if(i<2)
      printf(" ---------------------------");
      printf("\n");

  }
}

/*void imprimir_subtablero(subtablero *tablero) {
  for (int i = 0; i < 3; i++) {
    printf(" %c | %c | %c \n", tablero->tablero[i][0], tablero->tablero[i][1], tablero->tablero[i][2]);
    if (i < 2) {
      printf("---|---|---\n");
    }
  }
}

void imprimir_tablero_grande(tablerogeneral *tablero) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("Subtablero (%d, %d):\n", i, j);
      imprimir_subtablero(&tablero->subtableros[i][j]);
      printf("\n");
    }
  }
} */

char verificar_subtablero(subtablero *tablero) {
  for (int i = 0; i < 3; i++) {
    if (tablero->tablero[i][0] != ' ' && tablero->tablero[i][0] == tablero->tablero[i][1] && tablero->tablero[i][0] == tablero->tablero[i][2])
      return tablero->tablero[i][0];
  }
  for (int j = 0; j < 3; j++) {
    if (tablero->tablero[0][j] != ' ' && tablero->tablero[0][j] == tablero->tablero[1][j] && tablero->tablero[0][j] == tablero->tablero[2][j])
      return tablero->tablero[0][j];
  }
  if (tablero->tablero[0][0] != ' ' && tablero->tablero[0][0] == tablero->tablero[1][1] && tablero->tablero[0][0] == tablero->tablero[2][2])
    return tablero->tablero[0][0];
  if (tablero->tablero[0][2] != ' ' && tablero->tablero[0][2] == tablero->tablero[1][1] && tablero->tablero[0][2] == tablero->tablero[2][0])
    return tablero->tablero[0][2];

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tablero->tablero[i][j] == ' ') {
        return ' ';
      }
    }
  }
  return 'E';
}

char verificar_tablero(tablerogeneral *tablero, char turno) {
  for (int i = 0; i < 3; i++) {
    if (tablero->subtableros[i][0].ganador == 'E' && tablero->subtableros[i][1].ganador == 'E' && tablero->subtableros[i][2].ganador == 'E'){
      tablero->subtableros[i][0].ganador = turno;
      return tablero->subtableros[i][0].ganador;
    }
  }
  for (int i = 0; i < 3; i++) {
    if ((tablero->subtableros[i][0].ganador == turno || tablero->subtableros[i][0].ganador == 'E') &&
        (tablero->subtableros[i][1].ganador == turno || tablero->subtableros[i][1].ganador == 'E') &&
        (tablero->subtableros[i][2].ganador == turno || tablero->subtableros[i][2].ganador == 'E')) {
      return turno;
    }
  }
  for (int j = 0; j < 3; j++) {
    if ((tablero->subtableros[0][j].ganador == turno || tablero->subtableros[0][j].ganador == 'E') &&
        (tablero->subtableros[1][j].ganador == turno || tablero->subtableros[1][j].ganador == 'E') &&
        (tablero->subtableros[2][j].ganador == turno || tablero->subtableros[2][j].ganador == 'E')) {
      return turno;
    }
  }
  if ((tablero->subtableros[0][0].ganador == turno || tablero->subtableros[0][0].ganador == 'E') &&
      (tablero->subtableros[1][1].ganador == turno || tablero->subtableros[1][1].ganador == 'E') &&
      (tablero->subtableros[2][2].ganador == turno || tablero->subtableros[2][2].ganador == 'E')) {
    return turno;
  }
  if ((tablero->subtableros[0][2].ganador == turno || tablero->subtableros[0][2].ganador == 'E') &&
      (tablero->subtableros[1][1].ganador == turno || tablero->subtableros[1][1].ganador == 'E') &&
      (tablero->subtableros[2][0].ganador == turno || tablero->subtableros[2][0].ganador == 'E')) {
    return turno;
  }

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tablero->subtableros[i][j].ganador == ' ') {
        return ' ';
      }
    }
  }
  return 'E';
}


int subtablero_lleno(subtablero *tablero) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (tablero->tablero[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

int realizar_jugada(tablerogeneral *tablero, int subtablero_x, int subtablero_y, int x, int y, char jugador) {
  if (subtablero_x < 0 || subtablero_x >= 3 || subtablero_y < 0 || subtablero_y >= 3 || x < 0 || x >= 3 || y < 0 || y >= 3) {
    return 0;
  }
  if (tablero->subtableros[subtablero_x][subtablero_y].ganador != ' ' || tablero->subtableros[subtablero_x][subtablero_y].tablero[x][y] != ' ') {
    return 0;
  }

  tablero->subtableros[subtablero_x][subtablero_y].tablero[x][y] = jugador;
  tablero->subtableros[subtablero_x][subtablero_y].ganador = verificar_subtablero(&tablero->subtableros[subtablero_x][subtablero_y]);
  tablero->ganador = verificar_tablero(tablero, jugador);
  return 1;
}

void jueguito(tablerogeneral *tablero, char *nombreA, char *nombreB) {

  char turno = 'X';
  int subtablero_x = -1, subtablero_y = -1;
  char *nombreGanador;

  while (tablero->ganador == ' ') {
    for(int i = 0; i<1; i++)
        imprimir_filas(tablero);

    int x, y;

    if (subtablero_x == -1 || tablero->subtableros[subtablero_x][subtablero_y].ganador != ' ' || subtablero_lleno(&tablero->subtableros[subtablero_x][subtablero_y])) {
      printf("Jugador %c, elige el subtablero (fila columna) y la casilla (fila columna): ", turno);
    if (scanf("%d %d %d %d", &subtablero_x, &subtablero_y, &x, &y) != 4) {
      printf("Entrada inválida. Por favor, ingresá cuatro números.\n");
      while (getchar() != '\n');
        continue;
    }
    } else {
        printf("Jugador %c, elige la casilla (fila columna) en el subtablero %d %d: ", turno, subtablero_x, subtablero_y);
      if (scanf("%d %d", &x, &y) != 2) {
        printf("Entrada inválida. Por favor, ingresá dos números.\n");
        while (getchar() != '\n');
          continue;
      }
    }

    if (!realizar_jugada(tablero, subtablero_x, subtablero_y, x, y, turno)) {
      printf("Jugada inválida, intentá de nuevo.\n");
      continue;
    }

    if (tablero->subtableros[x][y].ganador != ' ' || subtablero_lleno(&tablero->subtableros[x][y])) {
      subtablero_x = -1;
      subtablero_y = -1;
    } else {
      subtablero_x = x;
      subtablero_y = y;
    }

    turno = (turno == 'X') ? 'O' : 'X';
  }

  if (tablero->ganador == 'E'){
    nombreGanador = "Empate";
  } else
  nombreGanador = (turno == 'X') ? nombreB : nombreA;
  if (tablero->ganador == 'E') {
    printf("El juego termino en empate!\n");
  }
  else
    printf("El juego ha terminado! Ganador: %c\n", tablero->ganador);
  imprimir_filas(tablero);

  guardar_resultado(tablero, nombreGanador);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Uso: %s <archivo de entrada> <archivo de salida>\n", argv[0]);
    return 1;
  }

  tablerogeneral tablero;
  inicio_tablero(&tablero);

  FILE *archivo = fopen("nombres.txt", "r");
  if (archivo == NULL) {
    printf("No se pudo abrir el archivo.\n");
    return 1;
  }

  char *nombres = malloc(sizeof(char) * 100);
  char *nombreA = malloc(sizeof(char) * 30);
  char *nombreB = malloc(sizeof(char) * 30);

  fread(nombres, sizeof(char), 100, archivo);
  fclose(archivo);

  separarnombres(nombres, nombreA, nombreB);

  free(nombres);

  jueguito(&tablero, nombreA, nombreB);

  free(nombreA);
  free(nombreB);

return 0;
}