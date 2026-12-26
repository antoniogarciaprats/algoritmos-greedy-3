/* Ejemplo 25. Dijkstra con montículo binario, inserción repetida y caminos. */
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define INF LONG_MAX

typedef struct { int destino, peso, siguiente; } Arco;
typedef struct { int n, num, cap; int *cabeza; Arco *arco; } Grafo;
typedef struct { long dist; int v; } Entrada;
typedef struct { Entrada *dato; int tam, cap, maximo; } Monticulo;

static void *reservar(void *p, size_t bytes) {
    p = realloc(p, bytes);
    if (p == NULL) { fprintf(stderr, "Memoria insuficiente\n"); exit(EXIT_FAILURE); }
    return p;
}

static Grafo crear_grafo(int n) {
    Grafo g = {n, 0, 16, reservar(NULL, (size_t)n * sizeof(int)),
               reservar(NULL, 16 * sizeof(Arco))};
    for (int i = 0; i < n; i++) g.cabeza[i] = -1;
    return g;
}

static void agregar_arco(Grafo *g, int u, int v, int peso) {
    if (g->num == g->cap) {
        g->cap *= 2;
        g->arco = reservar(g->arco, (size_t)g->cap * sizeof(Arco));
    }
    g->arco[g->num] = (Arco){v, peso, g->cabeza[u]};
    g->cabeza[u] = g->num++;
}

static int menor(Entrada a, Entrada b) {
    return a.dist != b.dist ? a.dist < b.dist : a.v < b.v;
}

static void insertar(Monticulo *m, Entrada x) {
    if (m->tam == m->cap) {
        m->cap = m->cap ? 2 * m->cap : 16;
        m->dato = reservar(m->dato, (size_t)m->cap * sizeof(Entrada));
    }
    int i = m->tam++;
    if (m->tam > m->maximo) m->maximo = m->tam;
    for (; i > 0 && menor(x, m->dato[(i - 1) / 2]); i = (i - 1) / 2) {
        m->dato[i] = m->dato[(i - 1) / 2];
    }
    m->dato[i] = x;
}

static Entrada extraer(Monticulo *m) {
    Entrada minimo = m->dato[0], x = m->dato[--m->tam];
    int i = 0;
    for (int c = 1; c < m->tam; c = 2 * i + 1) {
        if (c + 1 < m->tam && menor(m->dato[c + 1], m->dato[c])) c++;
        if (!menor(m->dato[c], x)) break;
        m->dato[i] = m->dato[c];
        i = c;
    }
    m->dato[i] = x;
    return minimo;
}

/* Rellena dist[] y previo[]; devuelve el tamaño máximo del montículo. */
static int dijkstra(const Grafo *g, int origen, long dist[], int previo[]) {
    Monticulo m = {NULL, 0, 0, 0};
    for (int v = 0; v < g->n; v++) { dist[v] = INF; previo[v] = -1; }
    dist[origen] = 0;
    insertar(&m, (Entrada){0, origen});
    while (m.tam > 0) {
        Entrada x = extraer(&m);
        if (x.dist > dist[x.v]) continue;           /* entrada obsoleta */
        for (int a = g->cabeza[x.v]; a != -1; a = g->arco[a].siguiente) {
            int w = g->arco[a].destino;
            long nueva = x.dist + g->arco[a].peso;
            if (nueva < dist[w]) {
                dist[w] = nueva;
                previo[w] = x.v;
                insertar(&m, (Entrada){nueva, w});
            }
        }
    }
    free(m.dato);
    return m.maximo;
}

/* Sigue la cadena de predecesores hasta el origen y escribe a la vuelta. */
static void escribir_camino(const int previo[], int v) {
    if (previo[v] != -1) {
        escribir_camino(previo, previo[v]);
        printf("-");
    }
    printf("%c", 'A' + v);
}

static uint64_t semilla = 7;
static int aleatorio(int limite) {
    semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
    return (int)(semilla / 65536u % (uint64_t)limite);
}

int main(void) {
    const int e[][3] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
                        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    Grafo g = crear_grafo(7);
    for (size_t i = 0; i < sizeof e / sizeof e[0]; i++) {
        agregar_arco(&g, e[i][0], e[i][1], e[i][2]);
        agregar_arco(&g, e[i][1], e[i][0], e[i][2]);
    }
    long dist[7];
    int previo[7];
    dijkstra(&g, 0, dist, previo);
    for (int v = 0; v < g.n; v++) {
        printf("%c: %2ld  ", 'A' + v, dist[v]);
        escribir_camino(previo, v);
        printf("\n");
    }
    free(g.cabeza);
    free(g.arco);

    /* Grafo dirigido grande: una cadena que lo conecta y arcos al azar. */
    const int n = 2000, extra = 10000;
    g = crear_grafo(n);
    for (int v = 1; v < n; v++) agregar_arco(&g, v - 1, v, aleatorio(100) + 1);
    for (int i = 0; i < extra; i++) {
        int u = aleatorio(n), v = aleatorio(n);
        agregar_arco(&g, u, v, aleatorio(100) + 1);
    }
    long *d = reservar(NULL, (size_t)n * sizeof *d), suma = 0;
    int *p = reservar(NULL, (size_t)n * sizeof *p);
    int maximo = dijkstra(&g, 0, d, p);
    for (int v = 0; v < n; v++) suma += d[v];
    printf("Grafo de %d vertices y %d arcos\n", n, g.num);
    printf("  Suma de distancias: %ld\n", suma);
    printf("  Tamano maximo del monticulo: %d\n", maximo);
    free(d);
    free(p);
    free(g.cabeza);
    free(g.arco);
    return 0;
}
