// Ejemplo 21. Árbol de recubrimiento mínimo con Kruskal y Union-Find.
#include <algorithm>
#include <cstdio>
#include <numeric>
#include <utility>
#include <vector>

struct Arista { int u, v, peso; };

class Conjuntos {
    std::vector<int> padre, tam;
public:
    explicit Conjuntos(int n) : padre(n), tam(n, 1) {
        std::iota(padre.begin(), padre.end(), 0);
    }
    int buscar(int x) {
        while (padre[x] != x) x = padre[x] = padre[padre[x]];
        return x;
    }
    bool unir(int a, int b) {
        a = buscar(a);
        b = buscar(b);
        if (a == b) return false;           // la arista cerraría un ciclo
        if (tam[a] < tam[b]) std::swap(a, b);
        padre[b] = a;
        tam[a] += tam[b];
        return true;
    }
};

int main() {
    const int n = 7;
    std::vector<Arista> aristas{{0, 1, 4}, {0, 2, 3}, {1, 2, 5}, {1, 3, 6},
                                {2, 3, 8}, {2, 4, 7}, {3, 4, 2}, {3, 5, 9},
                                {4, 5, 10}, {4, 6, 12}, {5, 6, 1}};
    std::sort(aristas.begin(), aristas.end(),
              [](const Arista& a, const Arista& b) { return a.peso < b.peso; });

    Conjuntos conjuntos(n);
    std::vector<Arista> arbol;
    for (const auto& a : aristas) {
        if (static_cast<int>(arbol.size()) == n - 1) break;
        const bool aceptada = conjuntos.unir(a.u, a.v);
        if (aceptada) arbol.push_back(a);
        std::printf("%c-%c (%2d): %s\n", 'A' + a.u, 'A' + a.v, a.peso,
                    aceptada ? "aceptada" : "rechazada, cierra un ciclo");
    }
    if (static_cast<int>(arbol.size()) == n - 1) {
        const int total = std::accumulate(arbol.begin(), arbol.end(), 0,
            [](int suma, const Arista& a) { return suma + a.peso; });
        std::printf("Peso del arbol minimo: %d\n", total);
    } else {
        std::printf("El grafo no es conexo\n");
    }
}
