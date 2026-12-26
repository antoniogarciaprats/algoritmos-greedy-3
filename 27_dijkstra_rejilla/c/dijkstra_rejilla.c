/* Ejemplo 27. Ruta de menor coste en un mapa de casillas (S = salida,
 * E = destino, # = muro, cifra = coste de entrar en la casilla). */
#include <limits.h>
#include <stdio.h>

#define FILAS 6
#define COLS 8
#define CASILLAS (FILAS * COLS)

typedef struct { int dist, casilla; } Entrada;

static int menor(Entrada a, Entrada b) {
    return a.dist != b.dist ? a.dist < b.dist : a.casilla < b.casilla;
}

static void insertar(Entrada h[], int *tam, Entrada x) {
    int i = (*tam)++;
    for (; i > 0 && menor(x, h[(i - 1) / 2]); i = (i - 1) / 2) h[i] = h[(i - 1) / 2];
    h[i] = x;
}

static Entrada extraer(Entrada h[], int *tam) {
    Entrada minimo = h[0], x = h[--(*tam)];
    int i = 0;
    for (int c = 1; c < *tam; c = 2 * i + 1) {
        if (c + 1 < *tam && menor(h[c + 1], h[c])) c++;
        if (!menor(h[c], x)) break;
        h[i] = h[c];
        i = c;
    }
    h[i] = x;
    return minimo;
}

int main(void) {
    char mapa[FILAS][COLS + 1] = {"S1291111", "1#2#1#91", "11115#21",
                                  "9#9#1#11", "2111112#", "1#911#1E"};
    const int df[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};  /* N, E, S, O */
    int dist[CASILLAS], previo[CASILLAS], salida = 0, destino = 0, tam = 0;
    Entrada h[4 * CASILLAS];            /* una entrada por movimiento posible */

    for (int k = 0; k < CASILLAS; k++) {
        dist[k] = INT_MAX;
        previo[k] = -1;
        if (mapa[k / COLS][k % COLS] == 'S') salida = k;
        if (mapa[k / COLS][k % COLS] == 'E') destino = k;
    }
    dist[salida] = 0;
    insertar(h, &tam, (Entrada){0, salida});
    while (tam > 0) {
        Entrada x = extraer(h, &tam);
        if (x.casilla == destino) break;            /* su distancia es definitiva */
        if (x.dist > dist[x.casilla]) continue;     /* entrada obsoleta */
        for (int m = 0; m < 4; m++) {
            int f = x.casilla / COLS + df[m], c = x.casilla % COLS + dc[m];
            if (f < 0 || f >= FILAS || c < 0 || c >= COLS || mapa[f][c] == '#') continue;
            int coste = mapa[f][c] == 'E' ? 1 : mapa[f][c] == 'S' ? 0 : mapa[f][c] - '0';
            int k = f * COLS + c;
            if (x.dist + coste < dist[k]) {
                dist[k] = x.dist + coste;
                previo[k] = x.casilla;
                insertar(h, &tam, (Entrada){dist[k], k});
            }
        }
    }
    if (dist[destino] == INT_MAX) {
        printf("No hay ruta\n");
        return 1;
    }
    int pasos = 0;
    for (int k = destino; k != salida; k = previo[k]) {
        if (k != destino) mapa[k / COLS][k % COLS] = '*';
        pasos++;
    }
    for (int f = 0; f < FILAS; f++) printf("%s\n", mapa[f]);
    printf("Coste minimo: %d en %d pasos\n", dist[destino], pasos);
    return 0;
}
