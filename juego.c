#include "juego.h"

int valoresNivel(NivelConfig *cfg){
    FILE *arch;
    arch = fopen("valNivel.txt","r");
    if(arch == NULL){
        printf("Error\n");
        return 0;
    }
    fscanf(arch,"%d %d %d",&cfg->filas,&cfg->columnas,&cfg->velocidadEnemigos);
    for(int i=0; i<3; i++){
        fscanf(arch," %c %d",&cfg->simbolo[i],&cfg->puntos[i]);
    }
    return 1;
}

void inicializarNivel(EstadoJuego *g, NivelConfig *cfg){
    srand(time(NULL));
    int idx, cE3=0;
    g->jugador.vidas = 3;
    g->jugador.score = 0;
    g->jugador.disparo = 0;
    g->jugador.x = COL/2;
    g->jugador.y = REN/2;
    g->nivel = *cfg;
    g->cuadRen = cfg->filas;
    g->cuadCol = cfg->columnas;
    g->enemigosX = 1;
    g->activo = 1;
    g->balas = NULL;

    g->enemigosY = 2;
    g->recdro = (Enemigo**)malloc(g->cuadRen*sizeof(Enemigo*));
    for (int i=0; i<g->cuadRen; i++){
        g->recdro[i] = (Enemigo*)malloc(g->cuadCol*sizeof(Enemigo));
        for(int j=0; j<g->cuadCol; j++){
            //Generar aleatoriamente a los enemigos, pero no puede haber más de 8 enemigos con valor de 30
            idx = rand()%3;
            if(idx == 0){
                if(cE3 <= 5){
                    g->recdro[i][j].simbolo = cfg->simbolo[idx];
                    g->recdro[i][j].puntos = cfg->puntos[idx];
                    cE3++;
                }else{
                    g->recdro[i][j].simbolo = cfg->simbolo[idx+1];
                    g->recdro[i][j].puntos = cfg->puntos[idx+1];
				}
            }
            else if(idx<3 && idx>=0){
                g->recdro[i][j].simbolo = cfg->simbolo[idx];
                g->recdro[i][j].puntos = cfg->puntos[idx];
            }
            g->recdro[i][j].activo = 1;
            g->recdro[i][j].x = 5 + j * 4;
            g->recdro[i][j].y = 2 + i * 2;
        }

    }

}

void procesarInput(EstadoJuego *g) {
    if (!_kbhit()) return;

    int tecla = _getch();

    if ((tecla == 'a' || tecla == 'A') && g->jugador.x > 2)
        g->jugador.x--;
    if ((tecla == 'd' || tecla == 'D') && g->jugador.x < COL - 3)
        g->jugador.x++;
    if (tecla == ' ')
        dispararJugador(g);
    if (tecla == 'q' || tecla == 'Q')
        g->activo = 0;
}

void liberarMemoria(EstadoJuego *g){
    for(int i=0; i<g->cuadRen; i++){
        free(g->recdro[i]);
    }
    free(g->recdro);
    g->recdro = NULL;
}
/* Funciones de balas
   (agregarBala / eliminarBala / liberarBalas dispararJugador / moverProyectiles */

/*Inserta una nueva bala al inicio
   dir en -1 la bala sube para el jugador y dir en +1 la bala baja para el enemigo*/
void agregarBala(EstadoJuego *g, int x, int y, int dir) {
    Bala *nueva = (Bala *)malloc(sizeof(Bala));
    if (!nueva) return;          // Si no tiene memoria, ignora el disparo

    nueva->x   = x;
    nueva->y   = y;
    nueva->dir = dir;
    nueva->sig = g->balas;       //enlaza nueva con g             
    g->balas   = nueva;
}

// Libera la memoria del nodo eliminado, y hace a anterior siguiente si anterior no es NULL
void eliminarBala(EstadoJuego *g, Bala *anterior, Bala *actual) {
    if (anterior)
        anterior->sig = actual->sig;
    else
        g->balas = actual->sig;  // se asigna nuevo frente para poder liberar el actual     

    free(actual);
}

// Libera toda la lista al terminar el juego                
void liberarBalas(EstadoJuego *g) {
    Bala *aux = g->balas;
    while (aux) {
        Bala *sig = aux->sig;
        free(aux);
        aux = sig;
    }
    g->balas = NULL;
}


void moverEnemigos(EstadoJuego *g){
    int minx=COL, max=0;
    for(int i=0; i< g->cuadRen; i++){
        for(int j=0; j<g->cuadCol; j++){
            if(g->recdro[i][j].activo){
                int x = g->recdro[i][j].x;
                if(x<minx)
                    minx = x;
                if(x>max){
                    max = x;
                }
            }
            
        }
    }

    int bajar = 0;

    if(max >= COL - 2 && g->enemigosX == 1){
        g->enemigosX = -1;
        bajar = 1;
    }
    if(minx <= 1 && g->enemigosX == -1){
        g->enemigosX = 1;
        bajar = 1;
    }
    for(int i = 0; i < g->cuadRen; i++){
    for(int j = 0; j < g->cuadCol; j++){
        if(g->recdro[i][j].activo){
            g->recdro[i][j].x += g->enemigosX;
            if(bajar)
                g->recdro[i][j].y++;
        }
    }
}

}

/*  Disparos
   AquÃ­ deberÃ­a de llamar a procesar input cada que el jugador aprieta espacio*/
void dispararJugador(EstadoJuego *g) {

   //verifica cooldown
    if (g->jugador.disparo > 0)
        return;

    //Cuenta balas
    int totalBalas    = 0;
    int balasJugador  = 0;
    Bala *aux = g->balas;
    while (aux) {
        totalBalas++;
        if (aux->dir == -1) balasJugador++;
        aux = aux->sig;
    }

    if (totalBalas   >= MAX_BALAS) return; // LÃ­mite Para todos
    if (balasJugador >= 3)         return; // MÃ¡ximo del jugador

    // Crea bala y reinicia enfriamiento
    // Crea la bala justo arriba del jugador, por eso las "coordenadas" por asÃ­ decirlo
    agregarBala(g, g->jugador.x, g->jugador.y - 1, -1);

    // Cooldown    
    g->jugador.disparo = FPS / 3;
}

void dispararEnemigo(EstadoJuego *g) {
    // Recolectar cuál enemigo es el más bajo de cada columna
    int tiradores[60];   // máximo de columnas posibles
    int numTiradores = 0;

    for (int j = 0; j < g->cuadCol; j++) {
        // Buscar desde abajo hacia arriba en esa columna
        for (int i = g->cuadRen - 1; i >= 0; i--) {
            if (g->recdro[i][j].activo) {
                tiradores[numTiradores++] = i * g->cuadCol + j;
                break;  // solo el más bajo de cada columna
            }
        }
    }

    if (numTiradores == 0) return;

    // Elegir uno al azar
    int idx = tiradores[rand() % numTiradores];
    int fila = idx / g->cuadCol;
    int col  = idx % g->cuadCol;

    agregarBala(g, g->recdro[fila][col].x,g->recdro[fila][col].y+1,1);
}

// Mover proyectiles Se llama una vez por freim 

void moverProyectiles(EstadoJuego *g) {

    // restar cooldown cada que pasa un frame
    if (g->jugador.disparo > 0)
        g->jugador.disparo--;

    //mueve las balas y elimina las que ya salieron de la pantalla
    Bala *anterior = NULL;
    Bala *aux      = g->balas;

    while (aux) {
        aux->y += aux->dir;  

        // Bordes del Ã¡rea de juego: filas 1..REN-2 son jugables        
        if (aux->y <= 0 || aux->y >= REN - 1) {
            Bala *sig = aux->sig;
            eliminarBala(g, anterior, aux);
            aux = sig;        // anterior no cambia entonces se salta el nodo   
        } else {
            anterior = aux;
            aux = aux->sig;
        }
    }
}

void verificarColisiones(EstadoJuego *g) {
    Bala *anterior = NULL;
    Bala *aux      = g->balas;

    while (aux) {
        int impacto = 0;

        if (aux->dir == -1) {
            for (int r = 0; r < g->cuadRen && !impacto; r++) {
                for (int c = 0; c < g->cuadCol && !impacto; c++) {
                    Enemigo *e = &g->recdro[r][c];
                    if (e->activo && aux->x == e->x && aux->y == e->y) {
                        g->jugador.score += e->puntos;
                        e->activo = 0;
                        impacto   = 1;
                    }
                }
            }
        } else {
            if (aux->y == g->jugador.y     &&
                aux->x >= g->jugador.x-1 &&
                aux->x <= g->jugador.x+1) {
                g->jugador.vidas--;
                if (g->jugador.vidas <= 0)
                    g->activo = 0;
                impacto = 1;
            }
        }

        if (impacto) {
            Bala *sig = aux->sig;
            eliminarBala(g, anterior, aux);
            aux = sig;
        } else {
            anterior = aux;
            aux      = aux->sig;
        }
    }
}

int enemigoLlegoAlJugador(EstadoJuego *g){
    for(int i=0; i<g->cuadRen; i++){
        for(int j=0; j<g->cuadCol; j++){
            if((g->recdro[i][j].activo==1)&&(g->recdro[i][j].y >= g->jugador.y))
                return 1;
        }
    }
    return 0;
}

int todosDestruidos(EstadoJuego *g){
    for(int i=0; i<g->cuadRen; i++){
        for(int j=0; j<g->cuadCol; j++){
            if(g->recdro[i][j].activo)
                return 0;
        }
    }
    return 1;
}


