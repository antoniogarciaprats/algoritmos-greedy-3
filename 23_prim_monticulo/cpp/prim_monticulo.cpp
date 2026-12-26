// Ejemplo 23. Prim con listas de adyacencia y montículo binario.
#include <cstdio>
#include <functional>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

using Grafo = std::vector<std::vector<std::pair<int, int>>>;    // (destino, peso)

int main() {
    const int n = 7;
    const std::vector<std::tuple<int, int, int>> aristas{
        {0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6}, {2, 3, 8}, {2, 4, 7},
        {3, 4, 2}, {3, 5, 9}, {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    Grafo g(n);
    for (const auto& [u, v, peso] : aristas) {
        g[u].emplace_back(v, peso);
        g[v].emplace_back(u, peso);
    }

    using Entrada = std::tuple<int, int, int>;                  // (peso, v, origen)
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<>> cola;
    std::vector<bool> en_arbol(n, false);
    int total = 0, dentro = 0, obsoletas = 0;
    cola.emplace(0, 0, -1);
    while (!cola.empty() && dentro < n) {
        const auto [peso, v, origen] = cola.top();
        cola.pop();
        if (en_arbol[v]) {                  // entrada obsoleta: se ignora
            ++obsoletas;
            continue;
        }
        en_arbol[v] = true;
        ++dentro;
        total += peso;
        if (origen >= 0)
            std::printf("Entra %c por %c-%c (%d)\n", 'A' + v, 'A' + origen, 'A' + v, peso);
        else
            std::printf("Entra %c como inicio\n", 'A' + v);
        for (const auto& [destino, p] : g[v])
            if (!en_arbol[destino]) cola.emplace(p, destino, v);
    }
    if (dentro < n) std::printf("El grafo no es conexo\n");
    std::printf("Peso del arbol minimo: %d\n", total);
    std::printf("Entradas obsoletas: %d, sin procesar: %zu\n", obsoletas, cola.size());
}
