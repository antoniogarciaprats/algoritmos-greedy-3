/* Ejemplo 24. Algoritmo de Dijkstra con matriz de adyacencia, O(V^2). */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#define V 7
#define INF INT_MAX

int main(void) {
    const int e[][3] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
                        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    int g[V][V], dist[V];
    bool fijado[V] = {false};
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        for (int j = 0; j < V; j++) g[i][j] = INF;
    }
    for (size_t i = 0; i < sizeof e / sizeof e[0]; i++) {
        g[e[i][0]][e[i][1]] = g[e[i][1]][e[i][0]] = e[i][2];
    }

    dist[0] = 0;
    for (int paso = 0; paso < V; paso++) {
        int u = -1;                 /* selección: no fijado con menor distancia */
        for (int v = 0; v < V; v++) {
            if (!fijado[v] && (u == -1 || dist[v] < dist[u])) u = v;
        }
        if (dist[u] == INF) break;  /* el resto es inalcanzable */
        fijado[u] = true;
        printf("Fija %c (%2d):", 'A' + u, dist[u]);
        for (int v = 0; v < V; v++) {           /* relajación de los arcos u-v */
            if (!fijado[v] && g[u][v] != INF && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                printf(" %c=%d", 'A' + v, dist[v]);
            }
        }
        printf("\n");
    }
    printf("Distancias desde A:");
    for (int v = 0; v < V; v++) printf(" %c=%d", 'A' + v, dist[v]);
    printf("\n");
    return 0;
}
