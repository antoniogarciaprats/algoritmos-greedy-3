// Ejemplo 25. Dijkstra con montículo binario, inserción repetida y caminos.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

using Grafo = std::vector<std::vector<std::pair<int, int>>>;    // (destino, peso)
constexpr long INF = std::numeric_limits<long>::max();

struct Resultado {
    std::vector<long> dist;
    std::vector<int> previo;
    size_t maximo = 0;                      // tamaño máximo del montículo
};

Resultado dijkstra(const Grafo& g, int origen) {
    Resultado r{std::vector<long>(g.size(), INF), std::vector<int>(g.size(), -1)};
    using Entrada = std::pair<long, int>;                       // (distancia, vértice)
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<>> cola;
    r.dist[origen] = 0;
    cola.emplace(0, origen);
    while (!cola.empty()) {
        r.maximo = std::max(r.maximo, cola.size());
        const auto [d, u] = cola.top();
        cola.pop();
        if (d > r.dist[u]) continue;                            // entrada obsoleta
        for (const auto& [v, peso] : g[u]) {
            if (d + peso < r.dist[v]) {
                r.dist[v] = d + peso;
                r.previo[v] = u;
                cola.emplace(r.dist[v], v);
            }
        }
    }
    return r;
}

// Sigue la cadena de predecesores hasta el origen y le da la vuelta.
std::string camino(const std::vector<int>& previo, int v) {
    std::string texto;
    for (; v != -1; v = previo[v]) {
        if (!texto.empty()) texto += '-';
        texto += static_cast<char>('A' + v);
    }
    std::reverse(texto.begin(), texto.end());
    return texto;
}

int main() {
    const std::vector<std::tuple<int, int, int>> aristas{
        {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    Grafo g(7);
    for (const auto& [u, v, peso] : aristas) {
        g[u].emplace_back(v, peso);
        g[v].emplace_back(u, peso);
    }
    const Resultado r = dijkstra(g, 0);
    for (int v = 0; v < 7; ++v)
        std::printf("%c: %2ld  %s\n", 'A' + v, r.dist[v], camino(r.previo, v).c_str());

    // Grafo dirigido grande: una cadena que lo conecta y arcos al azar.
    std::uint64_t semilla = 7;
    auto aleatorio = [&semilla](int limite) {
        semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
        return static_cast<int>(semilla / 65536u % static_cast<std::uint64_t>(limite));
    };
    const int n = 2000, extra = 10000;
    Grafo grande(n);
    for (int v = 1; v < n; ++v) grande[v - 1].emplace_back(v, aleatorio(100) + 1);
    for (int i = 0; i < extra; ++i) {
        const int u = aleatorio(n), v = aleatorio(n);
        grande[u].emplace_back(v, aleatorio(100) + 1);
    }
    const Resultado s = dijkstra(grande, 0);
    std::printf("Grafo de %d vertices y %d arcos\n", n, n - 1 + extra);
    std::printf("  Suma de distancias: %ld\n",
                std::accumulate(s.dist.begin(), s.dist.end(), 0L));
    std::printf("  Tamano maximo del monticulo: %zu\n", s.maximo);
}
