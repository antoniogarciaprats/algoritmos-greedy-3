"""Ejemplo 22. Algoritmo de Prim con matriz de adyacencia, O(V^2)."""
from math import inf

NOMBRES = "ABCDEFG"
ARISTAS = [(0, 1, 4), (0, 2, 3), (1, 2, 5), (1, 3, 6), (2, 3, 8), (2, 4, 7),
           (3, 4, 2), (3, 5, 9), (4, 5, 10), (4, 6, 12), (5, 6, 1)]


def crear_matriz(n: int, aristas) -> list[list[float]]:
    g = [[inf] * n for _ in range(n)]
    for u, v, peso in aristas:
        g[u][v] = g[v][u] = peso            # no dirigido
    return g


def main() -> None:
    n = len(NOMBRES)
    g = crear_matriz(n, ARISTAS)
    # coste[v]: arista más barata que une v con el árbol; origen[v]: su extremo.
    coste = [inf] * n
    origen = [-1] * n
    fuera = set(range(n))
    coste[0] = 0
    total = 0

    while fuera:
        # Selección: vértice externo más barato (a igualdad, el de menor índice).
        u = min(fuera, key=lambda v: (coste[v], v))
        if coste[u] == inf:
            print("El grafo no es conexo")
            return
        fuera.remove(u)
        total += coste[u]
        if origen[u] >= 0:
            print(f"Entra {NOMBRES[u]} por {NOMBRES[origen[u]]}-{NOMBRES[u]} ({coste[u]})")
        else:
            print(f"Entra {NOMBRES[u]} como inicio")
        for v in fuera:
            if g[u][v] < coste[v]:
                coste[v] = g[u][v]
                origen[v] = u
    print(f"Peso del arbol minimo: {total}")


if __name__ == "__main__":
    main()
