// Ejemplo 20. Conjuntos disjuntos: unión por tamaño y compresión de caminos.
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

class Conjuntos {
    std::vector<int> padre;
    std::vector<int> tam;               // válido solo en las raíces
    int componentes_;

public:
    explicit Conjuntos(int n) : padre(n), tam(n, 1), componentes_(n) {
        std::iota(padre.begin(), padre.end(), 0);   // cada elemento es su raíz
    }
    int componentes() const { return componentes_; }

    // Primera pasada: localiza la raíz. Segunda: cuelga de ella el camino.
    int buscar(int x) {
        int raiz = x;
        while (padre[raiz] != raiz) raiz = padre[raiz];
        while (padre[x] != raiz) x = std::exchange(padre[x], raiz);
        return raiz;
    }

    // Devuelve false si ambos elementos ya estaban en el mismo conjunto.
    bool unir(int a, int b) {
        a = buscar(a);
        b = buscar(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) std::swap(a, b);
        padre[b] = a;                   // el árbol pequeño cuelga del grande
        tam[a] += tam[b];
        --componentes_;
        return true;
    }

    void mostrar() const {
        std::cout << "padre:";
        for (int p : padre) std::cout << ' ' << p;
        std::cout << '\n';
    }
};

int main() {
    const std::vector<std::pair<int, int>> pares{{0, 1}, {2, 3}, {1, 3}, {4, 5},
                                                 {6, 7}, {5, 7}, {0, 2}, {3, 7}};
    Conjuntos c(8);
    for (const auto& [a, b] : pares) {
        const bool fusion = c.unir(a, b);
        std::cout << "unir(" << a << ", " << b << "): "
                  << (fusion ? "fusion" : "sin efecto")
                  << ", componentes = " << c.componentes() << '\n';
    }
    c.mostrar();
    std::cout << "buscar(7) = " << c.buscar(7) << '\n';
    c.mostrar();
}
