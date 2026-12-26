"""Ejemplo 25. Dijkstra con montículo binario, inserción repetida y caminos."""
from heapq import heappop, heappush
from math import inf

NOMBRES = "ABCDEFG"
ARISTAS = [(0, 1, 4), (0, 2, 3), (1, 2, 5), (1, 3, 6), (2, 3, 8), (2, 4, 7),
           (3, 4, 2), (3, 5, 9), (4, 5, 10), (4, 6, 12), (5, 6, 1)]


def dijkstra(grafo, origen: int):
    """Devuelve (distancias, predecesores, tamaño máximo del montículo)."""
    dist = [inf] * len(grafo)
    previo = [-1] * len(grafo)
    dist[origen] = 0
    cola = [(0, origen)]
    maximo = 0
    while cola:
        maximo = max(maximo, len(cola))
        d, u = heappop(cola)
        if d > dist[u]:                     # entrada obsoleta
            continue
        for v, peso in grafo[u]:
            if d + peso < dist[v]:
                dist[v] = d + peso
                previo[v] = u
                heappush(cola, (dist[v], v))
    return dist, previo, maximo


def camino(previo: list[int], v: int) -> str:
    """Sigue la cadena de predecesores hasta el origen y le da la vuelta."""
    vertices = []
    while v != -1:
        vertices.append(NOMBRES[v])
        v = previo[v]
    return "-".join(reversed(vertices))


def grafo_grande(n: int, extra: int, semilla: int):
    """Grafo dirigido: una cadena que lo conecta y arcos al azar."""
    def aleatorio(limite: int) -> int:
        nonlocal semilla
        semilla = (semilla * 1103515245 + 12345) % 2147483648
        return semilla // 65536 % limite

    grafo = [[] for _ in range(n)]
    for v in range(1, n):
        grafo[v - 1].append((v, aleatorio(100) + 1))
    for _ in range(extra):
        u, v = aleatorio(n), aleatorio(n)
        grafo[u].append((v, aleatorio(100) + 1))
    return grafo


def main() -> None:
    grafo = [[] for _ in NOMBRES]
    for u, v, peso in ARISTAS:
        grafo[u].append((v, peso))
        grafo[v].append((u, peso))
    dist, previo, _ = dijkstra(grafo, 0)
    for v, d in enumerate(dist):
        print(f"{NOMBRES[v]}: {d:2d}  {camino(previo, v)}")

    grande = grafo_grande(2000, 10000, semilla=7)
    dist, _, maximo = dijkstra(grande, 0)
    print(f"Grafo de {len(grande)} vertices y {sum(map(len, grande))} arcos")
    print(f"  Suma de distancias: {sum(dist)}")
    print(f"  Tamano maximo del monticulo: {maximo}")


if __name__ == "__main__":
    main()
