"""Ejemplo 27. Ruta de menor coste en un mapa de casillas.

S = salida, E = destino, # = muro, cifra = coste de entrar en la casilla.
"""
from heapq import heappop, heappush

MAPA = ["S1291111", "1#2#1#91", "11115#21",
        "9#9#1#11", "2111112#", "1#911#1E"]
MOVIMIENTOS = ((-1, 0), (0, 1), (1, 0), (0, -1))        # N, E, S, O


def coste(casilla: str) -> int:
    especiales = {"S": 0, "E": 1}
    return especiales[casilla] if casilla in especiales else int(casilla)


def localizar(mapa: list[str], letra: str) -> tuple[int, int]:
    return next((f, fila.index(letra)) for f, fila in enumerate(mapa) if letra in fila)


def ruta_minima(mapa: list[str]):
    """Devuelve (coste, lista de casillas) o None si no hay ruta."""
    salida, destino = localizar(mapa, "S"), localizar(mapa, "E")
    dist = {salida: 0}                      # las casillas ausentes son infinitas
    previo = {}
    cola = [(0, salida)]
    while cola:
        d, actual = heappop(cola)
        if actual == destino:               # su distancia ya es definitiva
            camino = [destino]
            while camino[-1] != salida:
                camino.append(previo[camino[-1]])
            return d, camino[::-1]
        if d > dist[actual]:                # entrada obsoleta
            continue
        for df, dc in MOVIMIENTOS:
            f, c = actual[0] + df, actual[1] + dc
            if not (0 <= f < len(mapa) and 0 <= c < len(mapa[0])) or mapa[f][c] == "#":
                continue
            nueva = d + coste(mapa[f][c])
            if nueva < dist.get((f, c), float("inf")):
                dist[f, c] = nueva
                previo[f, c] = actual
                heappush(cola, (nueva, (f, c)))
    return None


def main() -> None:
    resultado = ruta_minima(MAPA)
    if resultado is None:
        print("No hay ruta")
        return
    total, camino = resultado
    interior = set(camino[1:-1])
    for f, fila in enumerate(MAPA):
        print("".join("*" if (f, c) in interior else x for c, x in enumerate(fila)))
    print(f"Coste minimo: {total} en {len(camino) - 1} pasos")


if __name__ == "__main__":
    main()
