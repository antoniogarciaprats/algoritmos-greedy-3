// Ejemplo 24. Algoritmo de Dijkstra con matriz de adyacencia, O(V^2).
#include <cstdio>
#include <limits>
#include <tuple>
#include <vector>

constexpr int INF = std::numeric_limits<int>::max();

int main() {
    const int n = 7;
    const std::vector<std::tuple<int, int, int>> aristas{
        {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    std::vector<std::vector<int>> g(n, std::vector<int>(n, INF));
    for (const auto& [u, v, peso] : aristas) g[u][v] = g[v][u] = peso;

    std::vector<int> dist(n, INF);
    std::vector<bool> fijado(n, false);
    dist[0] = 0;
    for (int paso = 0; paso < n; ++paso) {
        int u = -1;                     // selección: no fijado con menor distancia
        for (int v = 0; v < n; ++v)
            if (!fijado[v] && (u == -1 || dist[v] < dist[u])) u = v;
        if (dist[u] == INF) break;      // el resto es inalcanzable
        fijado[u] = true;
        std::printf("Fija %c (%2d):", 'A' + u, dist[u]);
        for (int v = 0; v < n; ++v) {   // relajación de los arcos u-v
            if (!fijado[v] && g[u][v] != INF && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                std::printf(" %c=%d", 'A' + v, dist[v]);
            }
        }
        std::printf("\n");
    }
    std::printf("Distancias desde A:");
    for (int v = 0; v < n; ++v) std::printf(" %c=%d", 'A' + v, dist[v]);
    std::printf("\n");
}
