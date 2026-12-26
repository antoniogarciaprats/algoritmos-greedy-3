// Ejemplo 28. Los pesos negativos rompen Dijkstra: contraste con Bellman-Ford.
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <vector>

struct Arco { int u, v, peso; };
constexpr int INF = std::numeric_limits<int>::max();
const std::string NOMBRES = "SABC";

// Versión clásica: un vértice fijado no se vuelve a modificar.
std::vector<int> dijkstra(const std::vector<Arco>& arcos, int n) {
    std::vector<int> dist(n, INF);
    std::vector<bool> fijado(n, false);
    dist[0] = 0;
    for (;;) {
        int u = -1;
        for (int v = 0; v < n; ++v)
            if (!fijado[v] && dist[v] != INF && (u == -1 || dist[v] < dist[u])) u = v;
        if (u == -1) return dist;
        fijado[u] = true;
        for (const auto& a : arcos)
            if (a.u == u && !fijado[a.v] && dist[u] + a.peso < dist[a.v])
                dist[a.v] = dist[u] + a.peso;
    }
}

// Relaja todos los arcos n-1 veces; si aún mejora, hay un ciclo negativo.
std::optional<std::vector<int>> bellman_ford(const std::vector<Arco>& arcos, int n) {
    std::vector<int> dist(n, INF);
    dist[0] = 0;
    for (int ronda = 1; ronda <= n; ++ronda) {
        bool cambio = false;
        for (const auto& [u, v, peso] : arcos) {
            if (dist[u] != INF && dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                cambio = true;
            }
        }
        if (!cambio) return dist;
    }
    return std::nullopt;
}

void mostrar(const std::string& nombre, const std::vector<int>& dist) {
    std::cout << "  " << nombre << ':';
    for (size_t v = 0; v < dist.size(); ++v)
        std::cout << ' ' << NOMBRES[v] << '=' << dist[v];
    std::cout << '\n';
}

void probar(const std::string& titulo, const std::vector<Arco>& arcos) {
    const int n = static_cast<int>(NOMBRES.size());
    std::cout << titulo << '\n';
    mostrar("Dijkstra    ", dijkstra(arcos, n));
    if (const auto dist = bellman_ford(arcos, n))
        mostrar("Bellman-Ford", *dist);
    else
        std::cout << "  Bellman-Ford: hay un ciclo de peso negativo\n";
}

int main() {
    probar("Pesos no negativos", {{0, 1, 2}, {0, 2, 5}, {2, 1, 4}, {1, 3, 3}});
    probar("Arco B-A de peso -4", {{0, 1, 2}, {0, 2, 5}, {2, 1, -4}, {1, 3, 3}});
    probar("Con el ciclo A-C-B-A de peso -2",
           {{0, 1, 2}, {0, 2, 5}, {2, 1, -4}, {1, 3, 3}, {3, 2, -1}});
}
