#include "juego.h"

void configurarConsola() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo;
    GetConsoleMode(hOut, &modo);  
    SetConsoleMode(hOut, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING); 
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo); 
    cursorInfo.bVisible = FALSE; 
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

static void ponerEnPantalla(EstadoJuego *g, int x, int y, char c){
    if (x>0 && x<COL-1 && y>0 && y<REN-1){
        g->pantalla[y][x] = c;
    }
}

void moverCursor(int x, int y){
    printf("\033[%d;%dH",y+1,x+1); 
}

void dibujarPantalla(EstadoJuego *g){
    char simBala;
    limpiarPantalla(g);
    //para enemigos
    for (int i=0; i<g->cuadRen; i++)
        for (int j=0; j<g->cuadCol; j++)
            if (g->recdro[i][j].activo)
                ponerEnPantalla(g, g->recdro[i][j].x,g->recdro[i][j].y,g->recdro[i][j].simbolo);
 
    //para balas    
    Bala *cur=g->balas;
    while(cur){
        simBala = (cur->dir==-1)?'|':'v';
        ponerEnPantalla(g,cur->x,cur->y,simBala);
        cur = cur->sig;
    }
 
    ponerEnPantalla(g,g->jugador.x,g->jugador.y,'A');
    ponerEnPantalla(g,g->jugador.x-1,g->jugador.y,'/');
    ponerEnPantalla(g,g->jugador.x+1,g->jugador.y,'\\');
 
    printf("\033[H"); 
    for (int r = 0; r < REN; r++)
        printf("%s\n", g->pantalla[r]);

    printf("  Score: %-6d   Vidas: ", g->jugador.score);
    for (int i = 0; i < g->jugador.vidas; i++) printf("♥ ");
    printf("  [A/D o flechas: mover]  [Espacio: disparar]  [Q: salir]\n");
}

void limpiarPantalla(EstadoJuego *g){
    for (int i=0; i<REN; i++){
        memset(g->pantalla[i], ' ', COL);
        g->pantalla[i][COL] = '\0';
    }

    for (int i=0; i<COL; i++){
        g->pantalla[0][i] = '-';
        g->pantalla[REN-1][i] = '-';
    }
 
    for (int i=0; i<REN; i++){
        g->pantalla[i][0] = '|';
        g->pantalla[i][COL-1] = '|';
    }

    g->pantalla[0][0] = '*';
    g->pantalla[0][COL-1] = '*';
    g->pantalla[REN-1][0] = '*';
    g->pantalla[REN-1][COL-1] = '*';
}