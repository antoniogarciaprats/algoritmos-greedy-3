"""Ejemplo 28. Los pesos negativos rompen Dijkstra: contraste con Bellman-Ford."""
from math import inf

Arcos = list[tuple[str, str, int]]


def dijkstra(vertices: str, arcos: Arcos) -> dict[str, float]:
    """Versión clásica: un vértice fijado no se vuelve a modificar."""
    dist = dict.fromkeys(vertices, inf)
    dist["S"] = 0
    pendientes = list(vertices)
    while pendientes:
        u = min(pendientes, key=dist.get)
        if dist[u] == inf:
            break
        pendientes.remove(u)
        for origen, v, peso in arcos:
            if origen == u and v in pendientes:
                dist[v] = min(dist[v], dist[u] + peso)
    return dist


def bellman_ford(vertices: str, arcos: Arcos) -> dict[str, float] | None:
    """Relaja todos los arcos n-1 veces; None si hay un ciclo negativo."""
    dist = dict.fromkeys(vertices, inf)
    dist["S"] = 0
    for _ in vertices:                      # n rondas: la última solo comprueba
        cambio = False
        for u, v, peso in arcos:
            if dist[u] + peso < dist[v]:
                dist[v] = dist[u] + peso
                cambio = True
        if not cambio:
            return dist
    return None


def texto(dist: dict[str, float]) -> str:
    return "".join(f" {v}={d}" for v, d in dist.items())


def main() -> None:
    comunes = [("S", "A", 2), ("S", "B", 5)]
    casos = {
        "Pesos no negativos": comunes + [("B", "A", 4), ("A", "C", 3)],
        "Arco B-A de peso -4": comunes + [("B", "A", -4), ("A", "C", 3)],
        "Con el ciclo A-C-B-A de peso -2":
            comunes + [("B", "A", -4), ("A", "C", 3), ("C", "B", -1)],
    }
    for titulo, arcos in casos.items():
        print(titulo)
        print("  Dijkstra    :" + texto(dijkstra("SABC", arcos)))
        dist = bellman_ford("SABC", arcos)
        print("  Bellman-Ford:"
              + (" hay un ciclo de peso negativo" if dist is None else texto(dist)))


if __name__ == "__main__":
    main()
