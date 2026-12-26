/* Ejemplo 28. Los pesos negativos rompen Dijkstra: contraste con Bellman-Ford. */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_V 4
#define INF INT_MAX

typedef struct { int u, v, peso; } Arco;

static const char NOMBRES[MAX_V + 1] = "SABC";

/* Versión clásica: un vértice fijado no se vuelve a modificar. */
static void dijkstra(const Arco a[], int m, int n, int dist[]) {
    bool fijado[MAX_V] = {false};
    for (int v = 0; v < n; v++) dist[v] = INF;
    dist[0] = 0;
    for (int paso = 0; paso < n; paso++) {
        int u = -1;
        for (int v = 0; v < n; v++) {
            if (!fijado[v] && dist[v] != INF && (u == -1 || dist[v] < dist[u])) u = v;
        }
        if (u == -1) return;
        fijado[u] = true;
        for (int i = 0; i < m; i++) {
            if (a[i].u == u && !fijado[a[i].v] && dist[u] + a[i].peso < dist[a[i].v]) {
                dist[a[i].v] = dist[u] + a[i].peso;
            }
        }
    }
}

/* Relaja todos los arcos n-1 veces; si aún mejora, hay un ciclo negativo. */
static bool bellman_ford(const Arco a[], int m, int n, int dist[]) {
    for (int v = 0; v < n; v++) dist[v] = INF;
    dist[0] = 0;
    for (int ronda = 1; ronda <= n; ronda++) {
        bool cambio = false;
        for (int i = 0; i < m; i++) {
            if (dist[a[i].u] != INF && dist[a[i].u] + a[i].peso < dist[a[i].v]) {
                dist[a[i].v] = dist[a[i].u] + a[i].peso;
                cambio = true;
            }
        }
        if (!cambio) return true;
    }
    return false;
}

static void mostrar(const char *nombre, const int dist[], int n) {
    printf("  %s:", nombre);
    for (int v = 0; v < n; v++) printf(" %c=%d", NOMBRES[v], dist[v]);
    printf("\n");
}

static void probar(const char *titulo, const Arco a[], int m) {
    int dist[MAX_V];
    printf("%s\n", titulo);
    dijkstra(a, m, MAX_V, dist);
    mostrar("Dijkstra    ", dist, MAX_V);
    if (bellman_ford(a, m, MAX_V, dist)) {
        mostrar("Bellman-Ford", dist, MAX_V);
    } else {
        printf("  Bellman-Ford: hay un ciclo de peso negativo\n");
    }
}

int main(void) {
    const Arco sin_negativos[] = {{0, 1, 2}, {0, 2, 5}, {2, 1, 4}, {1, 3, 3}};
    const Arco un_negativo[] = {{0, 1, 2}, {0, 2, 5}, {2, 1, -4}, {1, 3, 3}};
    const Arco ciclo[] = {{0, 1, 2}, {0, 2, 5}, {2, 1, -4}, {1, 3, 3}, {3, 2, -1}};
    probar("Pesos no negativos", sin_negativos, 4);
    probar("Arco B-A de peso -4", un_negativo, 4);
    probar("Con el ciclo A-C-B-A de peso -2", ciclo, 5);
    return 0;
}
