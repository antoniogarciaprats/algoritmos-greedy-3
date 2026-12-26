/* Ejemplo 26. Dijkstra con montículo indexado y operación disminuir clave. */
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define N 2000
#define ARCOS (N - 1 + 10000)
#define INF LONG_MAX

typedef struct { int destino, peso, siguiente; } Arco;

static Arco arco[ARCOS];
static int cabeza[N], num_arcos;

static long dist[N];                    /* también es la clave del montículo */
static int monticulo[N];                /* vértices ordenados como montículo */
static int pos[N];                      /* pos[v]: índice de v; -1 si no está */
static int tam;

static int menor(int a, int b) {
    return dist[a] != dist[b] ? dist[a] < dist[b] : a < b;
}

static void colocar(int i, int v) { monticulo[i] = v; pos[v] = i; }

static void subir(int i) {
    int v = monticulo[i];
    for (; i > 0 && menor(v, monticulo[(i - 1) / 2]); i = (i - 1) / 2) {
        colocar(i, monticulo[(i - 1) / 2]);
    }
    colocar(i, v);
}

static void bajar(int i) {
    int v = monticulo[i];
    for (int h = 2 * i + 1; h < tam; h = 2 * i + 1) {
        if (h + 1 < tam && menor(monticulo[h + 1], monticulo[h])) h++;
        if (!menor(monticulo[h], v)) break;
        colocar(i, monticulo[h]);
        i = h;
    }
    colocar(i, v);
}

static int extraer(void) {
    int v = monticulo[0], ultimo = monticulo[--tam];
    if (tam > 0) {
        colocar(0, ultimo);
        bajar(0);
    }
    pos[v] = -1;
    return v;
}

static uint64_t semilla = 7;
static int aleatorio(int limite) {
    semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
    return (int)(semilla / 65536u % (uint64_t)limite);
}

static void agregar_arco(int u, int v, int peso) {
    arco[num_arcos] = (Arco){v, peso, cabeza[u]};
    cabeza[u] = num_arcos++;
}

int main(void) {
    for (int v = 0; v < N; v++) { cabeza[v] = -1; dist[v] = INF; pos[v] = -1; }
    for (int v = 1; v < N; v++) agregar_arco(v - 1, v, aleatorio(100) + 1);
    while (num_arcos < ARCOS) {
        int u = aleatorio(N), v = aleatorio(N);
        agregar_arco(u, v, aleatorio(100) + 1);
    }

    int maximo = 0, inserciones = 1, disminuciones = 0;
    dist[0] = 0;
    colocar(tam++, 0);
    while (tam > 0) {
        if (tam > maximo) maximo = tam;
        int u = extraer();              /* nunca hay entradas obsoletas */
        for (int a = cabeza[u]; a != -1; a = arco[a].siguiente) {
            int v = arco[a].destino;
            if (dist[u] + arco[a].peso >= dist[v]) continue;
            dist[v] = dist[u] + arco[a].peso;
            if (pos[v] == -1) {
                colocar(tam++, v);
                inserciones++;
            } else {
                disminuciones++;        /* ya estaba: solo cambia su clave */
            }
            subir(pos[v]);
        }
    }
    long suma = 0;
    for (int v = 0; v < N; v++) suma += dist[v];
    printf("Grafo de %d vertices y %d arcos\n", N, ARCOS);
    printf("  Suma de distancias: %ld\n", suma);
    printf("  Tamano maximo del monticulo: %d\n", maximo);
    printf("  Inserciones: %d\n", inserciones);
    printf("  Disminuciones de clave: %d\n", disminuciones);
    return 0;
}
