#ifndef GAME_H
#define GAME_H

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define COL 60
#define REN 25
#define FPS 15
#define MS_POR_FRAME (1000 / FPS)

#define MAX_BALAS   20
#define MAX_SCORES   5
#define MAX_NOMBRE  20

typedef struct{
    char simbolo;
    int  puntos;
    int  activo;
    int  x, y;
} Enemigo;

typedef struct Bala{
    int  x, y;
    int  dir;
    struct Bala *sig;
} Bala;

typedef struct{
    int  x, y;
    int  vidas;
    int  score;
    int  disparo;
    char nombre[MAX_NOMBRE];
} Jugador;

typedef struct{
    int  filas;
    int  columnas;
    int  velocidadEnemigos;
    char simbolo[3];
    int  puntos[3];
} NivelConfig;

typedef struct{
    Enemigo    **recdro;
    int          cuadRen;
    int          cuadCol;
    int          enemigosX;
    int          enemigosY;
    Bala        *balas;
    Jugador      jugador;
    NivelConfig  nivel;
    int          contadorFrames;
    int          activo;
    char         pantalla[REN][COL + 1];
} EstadoJuego;

int  valoresNivel(NivelConfig *cfg);
void inicializarNivel(EstadoJuego *g, NivelConfig *cfg);
void liberarMemoria(EstadoJuego *g);

void procesarInput(EstadoJuego *g);
void moverEnemigos(EstadoJuego *g);
void moverProyectiles(EstadoJuego *g);
void dispararJugador(EstadoJuego *g);
void dispararEnemigo(EstadoJuego *g);
void verificarColisiones(EstadoJuego *g);
int  todosDestruidos(EstadoJuego *g);
int  enemigoLlegoAlJugador(EstadoJuego *g);

void agregarBala(EstadoJuego *g, int x, int y, int dir);
void eliminarBala(EstadoJuego *g, Bala *anterior, Bala *actual);
void liberarBalas(EstadoJuego *g);

void limpiarPantalla(EstadoJuego *g);
void dibujarPantalla(EstadoJuego *g);

void configurarConsola();
void moverCursor(int x, int y);

void puntajes(EstadoJuego *g);
void verPuntajes();
void bajaLogica(EstadoJuego *g);
void bajaFisica(EstadoJuego *g);

#endif
