"""Ejemplo 23. Prim con listas de adyacencia y montículo binario."""
from heapq import heappop, heappush

NOMBRES = "ABCDEFG"
ARISTAS = [(0, 1, 4), (0, 2, 3), (1, 2, 5), (1, 3, 6), (2, 3, 8), (2, 4, 7),
           (3, 4, 2), (3, 5, 9), (4, 5, 10), (4, 6, 12), (5, 6, 1)]


def main() -> None:
    n = len(NOMBRES)
    grafo = [[] for _ in range(n)]          # grafo[u]: lista de (destino, peso)
    for u, v, peso in ARISTAS:
        grafo[u].append((v, peso))
        grafo[v].append((u, peso))

    cola = [(0, 0, -1)]                     # tuplas (peso, vértice, origen)
    en_arbol = set()
    total = obsoletas = 0
    while cola and len(en_arbol) < n:
        peso, v, origen = heappop(cola)
        if v in en_arbol:                   # entrada obsoleta: se ignora
            obsoletas += 1
            continue
        en_arbol.add(v)
        total += peso
        if origen >= 0:
            print(f"Entra {NOMBRES[v]} por {NOMBRES[origen]}-{NOMBRES[v]} ({peso})")
        else:
            print(f"Entra {NOMBRES[v]} como inicio")
        for destino, p in grafo[v]:
            if destino not in en_arbol:
                heappush(cola, (p, destino, v))
    if len(en_arbol) < n:
        print("El grafo no es conexo")
    print(f"Peso del arbol minimo: {total}")
    print(f"Entradas obsoletas: {obsoletas}, sin procesar: {len(cola)}")


if __name__ == "__main__":
    main()
