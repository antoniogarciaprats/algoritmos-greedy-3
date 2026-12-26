// Ejemplo 22. Algoritmo de Prim con matriz de adyacencia, O(V^2).
#include <cstdio>
#include <limits>
#include <vector>

constexpr int INF = std::numeric_limits<int>::max();
struct Arista { int u, v, peso; };
using Matriz = std::vector<std::vector<int>>;

Matriz crear_matriz(int n, const std::vector<Arista>& aristas) {
    Matriz g(n, std::vector<int>(n, INF));
    for (const auto& [u, v, peso] : aristas) g[u][v] = g[v][u] = peso;  // no dirigido
    return g;
}

int main() {
    const int n = 7;
    const Matriz g = crear_matriz(n, {{0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6},
                                      {2, 3, 8}, {2, 4, 7}, {3, 4, 2}, {3, 5, 9},
                                      {4, 5, 10}, {4, 6, 12}, {5, 6, 1}});
    // coste[v]: arista más barata que une v con el árbol; origen[v]: su extremo.
    std::vector<int> coste(n, INF), origen(n, -1);
    std::vector<bool> en_arbol(n, false);
    coste[0] = 0;
    int total = 0;

    for (int paso = 0; paso < n; ++paso) {
        int u = -1;                     // selección: vértice externo más barato
        for (int v = 0; v < n; ++v)
            if (!en_arbol[v] && (u == -1 || coste[v] < coste[u])) u = v;
        if (coste[u] == INF) {
            std::printf("El grafo no es conexo\n");
            return 1;
        }
        en_arbol[u] = true;
        total += coste[u];
        if (origen[u] >= 0)
            std::printf("Entra %c por %c-%c (%d)\n", 'A' + u, 'A' + origen[u], 'A' + u,
                        coste[u]);
        else
            std::printf("Entra %c como inicio\n", 'A' + u);
        for (int v = 0; v < n; ++v) {
            if (!en_arbol[v] && g[u][v] < coste[v]) {
                coste[v] = g[u][v];
                origen[v] = u;
            }
        }
    }
    std::printf("Peso del arbol minimo: %d\n", total);
}
