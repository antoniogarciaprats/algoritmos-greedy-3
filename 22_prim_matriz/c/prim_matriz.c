/* Ejemplo 22. Algoritmo de Prim con matriz de adyacencia, O(V^2). */
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

#define V 7
#define INF INT_MAX                 /* sin arista o sin conexión conocida */

typedef struct { int u, v, peso; } Arista;

int main(void) {
    const Arista e[] = {{0, 1, 4}, {0, 2, 3}, {1, 2, 5},  {1, 3, 6},  {2, 3, 8}, {2, 4, 7},
                        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    int g[V][V];
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) g[i][j] = INF;
    }
    for (size_t i = 0; i < sizeof e / sizeof e[0]; i++) {
        g[e[i].u][e[i].v] = g[e[i].v][e[i].u] = e[i].peso;      /* no dirigido */
    }

    /* coste[v]: arista más barata que une v con el árbol; origen[v]: su extremo. */
    int coste[V], origen[V], total = 0;
    bool en_arbol[V] = {false};
    for (int v = 0; v < V; v++) { coste[v] = INF; origen[v] = -1; }
    coste[0] = 0;

    for (int paso = 0; paso < V; paso++) {
        int u = -1;                 /* selección: vértice externo más barato */
        for (int v = 0; v < V; v++) {
            if (!en_arbol[v] && (u == -1 || coste[v] < coste[u])) u = v;
        }
        if (coste[u] == INF) {
            printf("El grafo no es conexo\n");
            return 1;
        }
        en_arbol[u] = true;
        total += coste[u];
        if (origen[u] >= 0) {
            printf("Entra %c por %c-%c (%d)\n", 'A' + u, 'A' + origen[u], 'A' + u, coste[u]);
        } else {
            printf("Entra %c como inicio\n", 'A' + u);
        }
        for (int v = 0; v < V; v++) {
            if (!en_arbol[v] && g[u][v] < coste[v]) {
                coste[v] = g[u][v];
                origen[v] = u;
            }
        }
    }
    printf("Peso del arbol minimo: %d\n", total);
    return 0;
}
