#include "juego.h"

#define ARCH_PUNT  "puntajes.dat"
#define MAX_REG     200

typedef struct {
    char   nombre[MAX_NOMBRE];
    int    puntos;
    time_t fecha;
} Score;

static void mostrarPuntajes();

//graba el registro usando el nombre ya guardado en g->jugador.nombre y muestra la tabla
void puntajes(EstadoJuego *g) {
    FILE  *arch;
    Score  s;

    strncpy(s.nombre, g->jugador.nombre, MAX_NOMBRE);
    s.nombre[MAX_NOMBRE - 1] = '\0';
    s.puntos = g->jugador.score;
    s.fecha  = time(NULL);

    arch = fopen(ARCH_PUNT, "ab");
    if (!arch) {
        printf("  Error: no se pudo abrir %s\n", ARCH_PUNT);
        return;
    }
    fwrite(&s, sizeof(Score), 1, arch);
    fclose(arch);

    printf("\n  === TABLA DE PUNTAJES ===\n");
    mostrarPuntajes();
}

//wrapper público para que el menú pueda mostrar la tabla sin necesitar EstadoJuego
void verPuntajes() {
    printf("\n  === TABLA DE PUNTAJES ===\n");
    mostrarPuntajes();
}

//carga registros, ordena mayor a menor y los imprime con fecha y hora
static void mostrarPuntajes() {
    FILE      *arch;
    Score      buf[MAX_REG];
    int        n = 0;
    char       fechaStr[30];
    struct tm *t;
    Score      tmp;

    arch = fopen(ARCH_PUNT, "rb");
    if (!arch) {
        printf("  Sin registros aun.\n");
        return;
    }

    while (n < MAX_REG && fread(&buf[n], sizeof(Score), 1, arch) == 1)
        n++;
    fclose(arch);

    //burbuja: mayor puntaje arriba
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (buf[j].puntos < buf[j + 1].puntos) {
                tmp        = buf[j];
                buf[j]     = buf[j + 1];
                buf[j + 1] = tmp;
            }

    printf("  %-4s  %-20s  %-8s  %s\n",
           "#", "Jugador", "Puntos", "Fecha y hora");
    printf("  %-4s  %-20s  %-8s  %s\n",
           "---", "--------------------", "--------", "-------------------");

    for (int i = 0; i < n; i++) {
        t = localtime(&buf[i].fecha);
        strftime(fechaStr, sizeof(fechaStr), "%d/%m/%Y  %H:%M", t);
        printf("  %-4d  %-20s  %-8d  %s\n",
               i + 1, buf[i].nombre, buf[i].puntos, fechaStr);
    }
    printf("\n");
}

void bajaLogica(EstadoJuego *g) { (void)g; }
void bajaFisica(EstadoJuego *g) { (void)g; }
