#include "juego.h"
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

void menu();
void jugar();
void GameOver(EstadoJuego*, int);

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    menu();
}

void menu(){
    int opc = 0;
    while(opc != 3){
        system("cls");
        printf("\n\n");
        printf("   \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x95\x97\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x95\x97  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x95\x97  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x95\x97\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x95\x97\n");
        printf("   ██╔════╝██╔══██╗██╔══██╗██╔════╝██╔════╝\n");
        printf("   ███████╗██████╔╝███████║██║     █████╗  \n");
        printf("   ╚════██║██╔═══╝ ██╔══██║██║     ██╔══╝  \n");
        printf("   ███████║██║     ██║  ██║╚██████╗███████╗\n");
        printf("   ╚══════╝╚═╝     ╚═╝  ╚═╝ ╚═════╝╚══════╝\n");
        printf("      \t\tI N V A D E R S\n\n");
        printf("   Enemigos:  V = 30 pts   M = 20 pts   W = 10 pts\n\n");
        printf("   [1] Jugar\n");
        printf("   [2] Ver puntajes\n");
        printf("   [3] Salir\n\n");
        printf("   Opcion: ");
        scanf("%d", &opc);
        switch(opc){
            case 1: jugar(); break;
            case 2:
                system("cls");
                verPuntajes();
                printf("   Presiona cualquier tecla para volver...");
                _getch();
                break;
        }
    }
}

void jugar(){
    EstadoJuego g;
    NivelConfig cfg;
    valoresNivel(&cfg);
    memset(&g, 0, sizeof(EstadoJuego));
    inicializarNivel(&g, &cfg);

    system("cls");
    printf("\n   Tu nombre: ");
    fflush(stdin);
    scanf("%19s", g.jugador.nombre);
    g.jugador.nombre[MAX_NOMBRE - 1] = '\0';

    configurarConsola();
    system("cls");

    while(g.activo){
        clock_t inicio = clock();
        procesarInput(&g);
        moverProyectiles(&g);
        verificarColisiones(&g);

        g.contadorFrames++;
        if(g.contadorFrames % g.nivel.velocidadEnemigos == 0){
            moverEnemigos(&g);
            dispararEnemigo(&g);
        }

        if(enemigoLlegoAlJugador(&g)){
            liberarMemoria(&g);
            GameOver(&g, 0);
            return;
        }
        else if(todosDestruidos(&g)){
            liberarMemoria(&g);
            GameOver(&g, 1);
            return;
        }

        dibujarPantalla(&g);
        clock_t fin = clock();
        int ms_usados   = (int)((fin - inicio) * 1000 / CLOCKS_PER_SEC);
        int ms_restantes = MS_POR_FRAME - ms_usados;
        if(ms_restantes > 0)
            Sleep(ms_restantes);
    }

    liberarMemoria(&g);
    GameOver(&g, 0);
}

void GameOver(EstadoJuego *g, int vd){
    system("cls");
    if(vd){
        printf("\n\n\t*** NIVEL COMPLETADO ***\n");
    } else {
        printf("\n\n\t--- GAME OVER ---\n");
    }
    printf("\n\tJugador: %s\n", g->jugador.nombre);
    printf("\tPuntaje Final: %d\n", g->jugador.score);
    puntajes(g);
    printf("\n\tPresiona cualquier tecla para volver al menu...");
    _getch();
}
