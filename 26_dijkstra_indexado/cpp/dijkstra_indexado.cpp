// Ejemplo 26. Dijkstra con montículo indexado y operación disminuir clave.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

using Grafo = std::vector<std::vector<std::pair<int, int>>>;    // (destino, peso)

class MonticuloIndexado {
    std::vector<int> dato;              // vértices ordenados como montículo
    std::vector<int> pos;               // pos[v]: índice de v; -1 si no está
    const std::vector<long>& clave;     // las distancias del algoritmo

    bool menor(int a, int b) const {
        return clave[a] != clave[b] ? clave[a] < clave[b] : a < b;
    }
    void intercambiar(int i, int j) {
        std::swap(dato[i], dato[j]);
        pos[dato[i]] = i;
        pos[dato[j]] = j;
    }
    void subir(int i) {
        for (; i > 0 && menor(dato[i], dato[(i - 1) / 2]); i = (i - 1) / 2)
            intercambiar(i, (i - 1) / 2);
    }
    void bajar(int i) {
        const int n = static_cast<int>(dato.size());
        for (int h = 2 * i + 1; h < n; h = 2 * i + 1) {
            if (h + 1 < n && menor(dato[h + 1], dato[h])) ++h;
            if (!menor(dato[h], dato[i])) return;
            intercambiar(i, h);
            i = h;
        }
    }

public:
    MonticuloIndexado(int n, const std::vector<long>& claves) : pos(n, -1), clave(claves) {}
    size_t size() const { return dato.size(); }
    bool contiene(int v) const { return pos[v] != -1; }
    void insertar(int v) {
        pos[v] = static_cast<int>(dato.size());
        dato.push_back(v);
        subir(pos[v]);
    }
    void clave_disminuida(int v) { subir(pos[v]); }
    int extraer() {
        const int v = dato.front();
        intercambiar(0, static_cast<int>(dato.size()) - 1);
        dato.pop_back();
        pos[v] = -1;
        if (!dato.empty()) bajar(0);
        return v;
    }
};

Grafo grafo_grande(int n, int extra, std::uint64_t semilla) {
    auto aleatorio = [&semilla](int limite) {
        semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
        return static_cast<int>(semilla / 65536u % static_cast<std::uint64_t>(limite));
    };
    Grafo g(n);
    for (int v = 1; v < n; ++v) g[v - 1].emplace_back(v, aleatorio(100) + 1);
    for (int i = 0; i < extra; ++i) {
        const int u = aleatorio(n), v = aleatorio(n);
        g[u].emplace_back(v, aleatorio(100) + 1);
    }
    return g;
}

int main() {
    const int n = 2000, extra = 10000;
    const Grafo g = grafo_grande(n, extra, 7);
    std::vector<long> dist(n, std::numeric_limits<long>::max());
    MonticuloIndexado m(n, dist);
    size_t maximo = 0;
    int inserciones = 1, disminuciones = 0;
    dist[0] = 0;
    m.insertar(0);
    while (m.size() > 0) {
        maximo = std::max(maximo, m.size());
        const int u = m.extraer();      // nunca hay entradas obsoletas
        for (const auto& [v, peso] : g[u]) {
            if (dist[u] + peso >= dist[v]) continue;
            dist[v] = dist[u] + peso;
            if (m.contiene(v)) {
                m.clave_disminuida(v);
                ++disminuciones;
            } else {
                m.insertar(v);
                ++inserciones;
            }
        }
    }
    std::cout << "Grafo de " << n << " vertices y " << n - 1 + extra << " arcos\n"
              << "  Suma de distancias: " << std::accumulate(dist.begin(), dist.end(), 0L)
              << "\n  Tamano maximo del monticulo: " << maximo
              << "\n  Inserciones: " << inserciones
              << "\n  Disminuciones de clave: " << disminuciones << '\n';
}
