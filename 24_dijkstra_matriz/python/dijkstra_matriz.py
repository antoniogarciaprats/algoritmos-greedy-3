"""Ejemplo 24. Algoritmo de Dijkstra con matriz de adyacencia, O(V^2)."""
from math import inf

NOMBRES = "ABCDEFG"
ARISTAS = [(0, 1, 4), (0, 2, 3), (1, 2, 5), (1, 3, 6), (2, 3, 8), (2, 4, 7),
           (3, 4, 2), (3, 5, 9), (4, 5, 10), (4, 6, 12), (5, 6, 1)]


def main() -> None:
    n = len(NOMBRES)
    g = [[inf] * n for _ in range(n)]
    for u, v, peso in ARISTAS:
        g[u][v] = g[v][u] = peso

    dist = [inf] * n
    dist[0] = 0
    pendientes = set(range(n))
    while pendientes:
        # Selección: el no fijado más cercano (a igualdad, el de menor índice).
        u = min(pendientes, key=lambda v: (dist[v], v))
        if dist[u] == inf:                  # el resto es inalcanzable
            break
        pendientes.remove(u)
        cambios = ""
        for v in sorted(pendientes):        # relajación de los arcos u-v
            if dist[u] + g[u][v] < dist[v]:
                dist[v] = dist[u] + g[u][v]
                cambios += f" {NOMBRES[v]}={dist[v]}"
        print(f"Fija {NOMBRES[u]} ({dist[u]:2d}):{cambios}")
    print("Distancias desde A:" + "".join(f" {x}={d}" for x, d in zip(NOMBRES, dist)))


if __name__ == "__main__":
    main()
